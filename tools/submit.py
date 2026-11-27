#!/usr/bin/env python3
"""Submit src/utvonal.cpp to the judge (CMS) and report the result. Standard library only.

Usage:
  tools/submit.py            submit the committed HEAD version, wait for the result, print it
  tools/submit.py --dry-run  run the safety checks and log in, but do not submit
  tools/submit.py --status   print the result of the latest submission on the judge (no submit)
  tools/submit.py --no-wait  submit and log it, but do not wait for the result (series: one every 301 s)
  tools/submit.py --code=C   submit src/utvonal.cpp as committed in C (pushed, with a logged run), not the working tree

Credentials come from the environment variables ALGOPRO_USER, ALGOPRO_PASSWORD, or from the git-ignored file
.env in the repo root (KEY=VALUE lines). Never commit them.

Safety checks before a submission (the last submission decides qualification, rules 5.4 and 6.1):
  - src/ and tools/ have no uncommitted changes and HEAD is pushed to origin;
  - results/log.csv has a run of the HEAD commit in which every local test is feasible
    (for a test logged several times, the last line counts);
  - at least 2 minutes since our last submission (rule 5.9; also enforced by the judge).
Policy (rule 7.1 forbids methodically exploiting the judge's answers): only submit versions that already won
the local seed comparison; never use the judge's per-test results to choose parameters.
Every submission is appended to results/submissions.csv.
"""
import csv, html.parser, http.client, http.cookiejar, json, os, re, subprocess, sys, time, urllib.parse, urllib.request, uuid

BASE = "https://cms.algopro.hu/algopro-challenge-2026"
TASK = "utvonal"
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOURCE = os.path.join(ROOT, "src", "utvonal.cpp")
LOG = os.path.join(ROOT, "results", "log.csv")
SUBLOG = os.path.join(ROOT, "results", "submissions.csv")
MIN_GAP = 301  # seconds between submissions (judge: 300 since 2026-11-27 09:53 UTC, before 120)


def die(msg):
    print("submit: " + msg, file=sys.stderr)
    sys.exit(1)


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True).stdout.strip()


# ---------------------------------------------------------------- safety checks

def check_repo(target="HEAD"):
    if target == "HEAD" and git("status", "--porcelain", "--", "src", "tools"):
        die("src/ or tools/ has uncommitted changes")
    head = git("rev-parse", target)
    if not head:
        die(f"unknown commit {target}")
    if not git("branch", "-r", "--contains", head):
        die("HEAD is not pushed")
    short = git("rev-parse", "--short", head)
    # the logged run must be of the code at HEAD: any commit since the last change of src/ has the same code
    code = git("log", "-1", "--format=%h", head, "--", "src")
    same = set(git("log", "--format=%h", f"{code}~1..{head}").split())
    last = {}
    with open(LOG) as f:
        for row in csv.DictReader(f):
            if row["commit"] in same:
                last[row["test"]] = row["feasible"]
    tests = sorted(os.path.basename(p)[:-3] for p in os.listdir(os.path.join(ROOT, "task")) if re.match(r"t\d+.*\.in$", p))
    missing = [t for t in tests if t not in last]
    if missing:
        die(f"no logged run of the code commit {code} for: {' '.join(missing)} (run tools/run_all.sh)")
    bad = [t for t in tests if last[t] != "1"]
    if bad:
        die(f"logged run of {code} is infeasible on: {' '.join(bad)} (rerun those tests)")
    return short, code


def check_gap():
    if not os.path.exists(SUBLOG):
        return
    with open(SUBLOG) as f:
        rows = list(csv.DictReader(f))
    if rows:
        wait = MIN_GAP - (time.time() - float(rows[-1]["unix_time"]))
        if wait > 0:
            die(f"last submission was less than {MIN_GAP} s ago; wait {wait:.0f} s")


# ---------------------------------------------------------------- HTTP

class Session:
    def __init__(self):
        self.jar = http.cookiejar.CookieJar()
        self.opener = urllib.request.build_opener(urllib.request.HTTPCookieProcessor(self.jar))

    def get(self, url):
        for attempt in range(3):
            with self.opener.open(url, timeout=60) as r:
                try:
                    return r.geturl(), r.read().decode("utf-8", "replace")
                except http.client.IncompleteRead as e:  # the server sometimes cuts the body short
                    if attempt == 2:
                        return r.geturl(), e.partial.decode("utf-8", "replace")
            time.sleep(2)

    def post(self, url, data, headers=None):
        req = urllib.request.Request(url, data=data, headers=headers or {})
        with self.opener.open(req, timeout=60) as r:
            try:
                return r.geturl(), r.read().decode("utf-8", "replace")
            except http.client.IncompleteRead as e:  # cut body: never resend a POST (it could submit twice)
                return r.geturl(), e.partial.decode("utf-8", "replace")

    def xsrf(self):
        for c in self.jar:
            if c.name == "_xsrf":
                return c.value
        return None


class Forms(html.parser.HTMLParser):
    """Collects the forms of a page: action, enctype, hidden inputs, file inputs and select options."""

    def __init__(self):
        super().__init__()
        self.forms, self.cur, self.select = [], None, None

    def handle_starttag(self, tag, attrs):
        a = dict(attrs)
        if tag == "form":
            self.cur = {"action": a.get("action", ""), "enctype": a.get("enctype", ""), "hidden": {}, "files": [],
                        "selects": {}}
            self.forms.append(self.cur)
        elif self.cur is not None and tag == "input":
            if a.get("type") == "hidden":
                self.cur["hidden"][a.get("name")] = a.get("value", "")
            elif a.get("type") == "file":
                self.cur["files"].append(a.get("name"))
        elif self.cur is not None and tag == "select":
            self.select = a.get("name")
            self.cur["selects"][self.select] = []
        elif self.cur is not None and tag == "option" and self.select:
            self.cur["selects"][self.select].append(a.get("value"))

    def handle_endtag(self, tag):
        if tag == "form":
            self.cur = None
        elif tag == "select":
            self.select = None


def forms_of(page):
    p = Forms()
    p.feed(page)
    return p.forms


def load_env():
    """Reads KEY=VALUE lines of the git-ignored .env file; variables already in the environment win."""
    path = os.path.join(ROOT, ".env")
    if not os.path.exists(path):
        return
    for line in open(path):
        line = line.strip()
        if line and not line.startswith("#") and "=" in line:
            k, v = line.split("=", 1)
            os.environ.setdefault(k.strip(), v.strip().strip("'\""))


def login(s):
    load_env()
    user, pw = os.environ.get("ALGOPRO_USER"), os.environ.get("ALGOPRO_PASSWORD")
    if not user or not pw:
        die("set ALGOPRO_USER and ALGOPRO_PASSWORD in the environment or in .env")
    url, page = s.get(BASE)
    f = [f for f in forms_of(page) if f["action"].endswith("/login")]
    if not f:
        return  # already logged in
    data = dict(f[0]["hidden"])
    data.update({"username": user, "password": pw, "next": "/algopro-challenge-2026"})
    url, page = s.post(urllib.parse.urljoin(BASE + "/", "login"), urllib.parse.urlencode(data).encode())
    if "login_error" in url or any(x["action"].endswith("/login") for x in forms_of(page)):
        die("login failed")


def submissions_page(s):
    return s.get(f"{BASE}/tasks/{TASK}/submissions")


def submission_ids(page):
    """Submission ids in page order, newest first (the ids themselves are random, not sequential)."""
    return re.findall(r'data-submission="(\d+)"', page)


def submit(s, src=None):
    url, page = submissions_page(s)
    forms = [f for f in forms_of(page) if "multipart" in f["enctype"] and f["files"]]
    if not forms:
        die("submit form not found on the task page")
    form = forms[0]
    fields = dict(form["hidden"])
    if "language" in form["selects"]:
        langs = [l for l in form["selects"]["language"] if l]
        cpp = [l for l in langs if "C++20" in l] or [l for l in langs if "C++" in l]
        if not cpp:
            die(f"no C++ language among {langs}")
        fields["language"] = cpp[0]
    before = set(submission_ids(page))
    boundary = uuid.uuid4().hex
    body = b""
    for k, v in fields.items():
        body += f'--{boundary}\r\nContent-Disposition: form-data; name="{k}"\r\n\r\n{v}\r\n'.encode()
    if src is None:
        src = open(SOURCE, "rb").read()
    body += (f'--{boundary}\r\nContent-Disposition: form-data; name="{form["files"][0]}"; filename="utvonal.cpp"\r\n'
             f"Content-Type: text/x-c++src\r\n\r\n").encode() + src + b"\r\n"
    body += f"--{boundary}--\r\n".encode()
    action = urllib.parse.urljoin(url, form["action"])
    url, page = s.post(action, body, {"Content-Type": f"multipart/form-data; boundary={boundary}"})
    new = [i for i in submission_ids(page) if i not in before]
    if not new:  # the answer may have been cut short: look at the list itself
        new = [i for i in submission_ids(submissions_page(s)[1]) if i not in before]
    if not new:
        msg = re.findall(r'class="alert[^"]*"[^>]*>(.*?)</div>', page, re.S)
        try:  # CMS reports a refusal as a notification (e.g. "Túl gyakori beküldések!")
            notes = json.loads(s.get(BASE + "/notifications")[1])
            msg = msg or [n["subject"] + ": " + n["text"] for n in notes[-1:] if n.get("level") == "error"]
        except Exception:
            pass
        die("submission not accepted: " + (" ".join(re.sub(r"<[^>]+>|\s+", " ", m) for m in msg) or "unknown"))
    return new[0], fields.get("language", "")


class Rows(html.parser.HTMLParser):
    """Text of every table row."""

    def __init__(self):
        super().__init__()
        self.rows, self.row, self.cell = [], None, None

    def handle_starttag(self, tag, attrs):
        if tag == "tr":
            self.row = []
        elif tag in ("td", "th") and self.row is not None:
            self.cell = ""

    def handle_endtag(self, tag):
        if tag in ("td", "th") and self.row is not None and self.cell is not None:
            self.row.append(" ".join(self.cell.split()))
            self.cell = None
        elif tag == "tr" and self.row is not None:
            if self.row:
                self.rows.append(self.row)
            self.row = None

    def handle_data(self, data):
        if self.cell is not None:
            self.cell += data


def wait_result(s, sid):
    for _ in range(120):  # up to 20 minutes
        _, txt = s.get(f"{BASE}/tasks/{TASK}/submissions/{sid}")
        try:
            st = json.loads(txt)
        except ValueError:
            die("unexpected status answer: " + txt[:200])
        if st.get("status") in (2, 5) or "score" in str(st.get("status_text", "")).lower():
            return st
        time.sleep(10)
    die(f"submission {sid}: no result after 20 minutes")


def details(s, sid):
    _, page = s.get(f"{BASE}/tasks/{TASK}/submissions/{sid}/details")
    p = Rows()
    p.feed(page)
    return p.rows


def report(s, sid, save=None):
    """Prints the total and one line per judge test (cost, target G, G/X, score, time); optionally saves it."""
    st = wait_result(s, sid)
    score = st.get("public_score", st.get("score"))
    lines = [f"submission {sid}: {st.get('status_text', '')} score {score}",
             "test            cost          target     G/X   score   time"]
    k = 0
    for row in details(s, sid):
        m = re.search(r"cost=([\d.]+) target=([\d.]+)", " ".join(row))
        if m:
            x, g = float(m.group(1)), float(m.group(2))
            tm = row[3] if len(row) > 3 else ""
            lines.append(f"{k:4d} {x:15.2f} {g:15.2f} {g / x:7.4f} {min(1, (g / x) ** 3):7.4f}   {tm}")
            k += 1
        elif row and not row[0].startswith("#"):
            lines.append("  " + " | ".join(row))
    print("\n".join(lines))
    if save:
        os.makedirs(os.path.dirname(save), exist_ok=True)
        with open(save, "w") as f:
            f.write("\n".join(lines) + "\n")
    return st, score


def main():
    args = sys.argv[1:]
    target = next((a.split("=", 1)[1] for a in args if a.startswith("--code=")), "HEAD")
    unknown = [a for a in args if a not in ("--status", "--dry-run", "--no-wait") and not a.startswith("--code=")]
    if unknown:  # an unknown option (e.g. --help) must never fall through to a submission
        die(f"unknown option {' '.join(unknown)}; usage: see the top of tools/submit.py")
    s = Session()
    if "--status" in args:
        login(s)
        ids = submission_ids(submissions_page(s)[1])
        if not ids:
            die("no submissions yet")
        report(s, ids[0])
        return
    short, code = check_repo(target)
    check_gap()
    login(s)
    if "--dry-run" in args:
        print(f"dry run: checks passed for code commit {code} (HEAD {short}), login ok")
        return
    src = None if target == "HEAD" else subprocess.run(["git", "show", f"{code}:src/utvonal.cpp"], cwd=ROOT, capture_output=True).stdout
    if src is not None and not src:
        die(f"no src/utvonal.cpp in {code}")
    sid, lang = submit(s, src)
    now = time.time()
    new = not os.path.exists(SUBLOG)
    with open(SUBLOG, "a", newline="") as f:
        w = csv.writer(f)
        if new:
            w.writerow(["timestamp", "unix_time", "commit", "submission", "language", "score"])
        w.writerow([time.strftime("%Y-%m-%dT%H:%M:%S"), f"{now:.0f}", code, sid, lang, ""])
    print(f"submitted code commit {code} as submission {sid} ({lang})")
    if "--no-wait" in args:  # the score stays empty here; the ranking server's /sublist has it (tools/rivals.py)
        return
    st, score = report(s, sid, os.path.join(ROOT, "results", "judge", f"{code}.txt"))
    with open(SUBLOG) as f:
        rows = list(csv.reader(f))
    rows[-1][-1] = str(score)
    with open(SUBLOG, "w", newline="") as f:
        csv.writer(f).writerows(rows)


if __name__ == "__main__":
    main()
