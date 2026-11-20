#!/usr/bin/env python3
"""Útvonaltervezés – megjelenítő a bemenethez és (opcionálisan) a hozzá tartozó kimenethez.

Futtatás:
  python3 megjelenito.py BEMENET [KIMENET] [--nap Q] [--png KEP.png]

  BEMENET   egy teszt bemenete (például `t00_pelda.in`)
  KIMENET   a bemenethez tartozó megoldás (például `t00_pelda.out`), a feladat kimeneti formátumában (nem kötelező)
  --nap Q   kezdetben a Q-adik nap látszik (0: az összes nap együtt, ez az alapértelmezés)
  --png F   ablak helyett az F képfájlba ment

Kell hozzá: Python 3.8+, numpy, matplotlib (telepítés például `pip install numpy matplotlib`).

Mit mutat:
  - a helyszíneket az x, y koordinátáik szerint (km-ben, a raktár az origóban); kék a városi,
    narancs a vidéki helyszín, a fekete csillag a raktár;
  - kimenettel az útvonalakat (raktár -> helyszínek a megadott sorrendben -> raktár, egyenes
    szakaszokkal, útvonalanként más színnel), a teljes költséget és a bontását, valamint az első
    szabálysértést, ha a megoldás nem megengedett;
  - egy kiválasztott napon csak az aznap meglátogatandó helyszíneket és az aznapi útvonalakat
    (a kimaradó helyszínek nélkül), piros körrel a késő látogatásokat.
  - a háttérben négyzetrácsot kerek rácsközzel (1, 2 vagy 5 · 10^k km; nagyításkor igazodik), a bal
    alsó sarokban a rácsköz és a kis négyzet mérete; a két tengely léptéke azonos.
  A koordináták csak tájékoztatók: a távolság és a menetidő a bemenet d és t mátrixából jön, az
  egyenes szakaszok csak a sorrendet mutatják.

Kezelés az ablakban:
  görgő                nagyítás / kicsinyítés a kurzor körül
  bal gomb + húzás     a nézet mozgatása
  kattintás egy pontra a helyszín adatai; kimenettel az útvonala kiemelve, a megállók sorszámával;
                       egy kiválasztott napon az érkezés, a kiszolgálás kezdete és a késés is
  jobbra / balra nyíl  következő / előző nap (az „összes nap” nézet is a sorban van)
  0                    vissza az összes nap nézetre
  r                    teljes nézet
  Esc                  a kijelölés törlése

A költség számítása a feladat leírása szerint történik (napi díj, km-díj, késési büntetés).
A beadáskor kapott pontszámot nem számolja ki a program.
"""
from __future__ import annotations

import argparse
import os
import sys
from pathlib import Path

import numpy as np

MAX_TAU = 10**9
COLORS = {"varosi": "#1f6fb4", "videki": "#e07b10", "raktar": "#111111", "keses": "#d62728"}


# ---------------------------------------------------------------- beolvasás

class InputError(Exception):
    """A bemenet nem olvasható."""


class OutputError(Exception):
    """A kimenet formailag hibás, vagy nem ehhez a bemenethez tartozik."""


def read_input(path: Path) -> dict:
    """A bemenet beolvasása (formátum: a feladat leírása, Bemenet)."""
    try:
        tok = Path(path).read_text().split()
    except OSError as e:
        raise InputError(f"nem olvasható: {e}")
    pos = 0

    def ints(k: int) -> list[int]:
        nonlocal pos
        if pos + k > len(tok):
            raise InputError("váratlanul véget ért a fájl")
        try:
            out = list(map(int, tok[pos:pos + k]))
        except ValueError:
            raise InputError(f"nem egész szám a {pos + 1}. szám környékén")
        pos += k
        return out

    def real() -> float:
        nonlocal pos
        if pos >= len(tok):
            raise InputError("váratlanul véget ért a fájl")
        pos += 1
        try:
            return float(tok[pos - 1])
        except ValueError:
            raise InputError(f"nem szám: '{tok[pos - 1][:20]}'")

    N, Q, K, C, M, V, T = ints(7)
    SV, DV = ints(2)
    PV = real()
    SF, DF = ints(2)
    PF = real()
    G, = ints(1)
    loc = np.array(ints(6 * N), dtype=np.int64).reshape(N, 6)
    n1 = N + 1
    d = np.array(ints(n1 * n1), dtype=np.int64).reshape(n1, n1)
    t = np.array(ints(n1 * n1), dtype=np.int64).reshape(n1, n1)
    days = []                               # days[q] = {i: (e, f)}
    for _ in range(Q):
        L = ints(1)[0]
        rows = ints(3 * L)
        days.append({rows[3 * k]: (rows[3 * k + 1], rows[3 * k + 2]) for k in range(L)
                     if rows[3 * k + 1] > 0 or rows[3 * k + 2] > 0})
    if pos != len(tok):
        raise InputError("felesleges adat a fájl végén")
    return dict(N=N, Q=Q, K=K, C=C, M=M, V=V, T=T, G=G, SV=SV, DV=DV, PV=PV, SF=SF, DF=DF, PF=PF,
                r=loc[:, 0], a=loc[:, 1], b=loc[:, 2], w=loc[:, 3], xy=loc[:, 4:6], d=d, t=t, days=days)


def read_output(path: Path, I: dict) -> list[tuple[int, list[int]]]:
    """A kimenet beolvasása és formai ellenőrzése: [(tau, [i_1, ..., i_m]), ...]."""
    try:
        tok = Path(path).read_text().split()
    except OSError as e:
        raise OutputError(f"nem olvasható: {e}")
    pos = 0

    def nxt(what: str) -> int:
        nonlocal pos
        if pos >= len(tok):
            raise OutputError(f"váratlanul véget ért a fájl ({what} helyett)")
        try:
            v = int(tok[pos])
        except ValueError:
            raise OutputError(f"nem egész szám: '{tok[pos][:20]}' ({what})")
        pos += 1
        return v

    N, K, T = I["N"], I["K"], I["T"]
    R = nxt("az útvonalak száma")
    if not 1 <= R <= K:
        raise OutputError(f"az útvonalak száma {R}, de 1 és K = {K} között kell lennie")
    seen = [False] * (N + 1)
    routes = []
    for r in range(1, R + 1):
        tau = nxt(f"a(z) {r}. útvonal indulási ideje")
        m = nxt(f"a(z) {r}. útvonal hossza")
        if not T <= tau <= MAX_TAU:
            raise OutputError(f"a(z) {r}. útvonal indulási ideje {tau}, de T = {T} és {MAX_TAU} között kell lennie")
        if not 1 <= m <= N:
            raise OutputError(f"a(z) {r}. útvonal hossza {m}, de 1 és N = {N} között kell lennie")
        ids = [nxt(f"a(z) {r}. útvonal helyszíne") for _ in range(m)]
        for x in ids:
            if not 1 <= x <= N:
                raise OutputError(f"a(z) {r}. útvonalon érvénytelen helyszín: {x} (1 és {N} között lehet); "
                                  f"lehet, hogy a kimenet egy másik teszthez tartozik")
            if seen[x]:
                raise OutputError(f"a(z) {x}. helyszín többször szerepel")
            seen[x] = True
        routes.append((tau, ids))
    if pos != len(tok):
        raise OutputError(f"felesleges adat a fájl végén ({len(tok) - pos} szám)")
    miss = [i for i in range(1, N + 1) if not seen[i]]
    if miss:
        raise OutputError(f"{len(miss)} helyszín egyik útvonalon sincs (például a(z) {miss[0]}.); "
                          f"lehet, hogy a kimenet egy másik teszthez tartozik")
    return routes


# ---------------------------------------------------------------- költség

def evaluate(I: dict, routes: list) -> dict:
    """A megoldás kiértékelése naponként és útvonalanként, a feladat szabályai szerint.

    Visszaad: total, base, km, pen, cars, late, errors (a szabálysértések a nap, útvonal szerinti
    sorrendben), days[q] = útvonal-napok listája, visit[(q, i)] = (útvonal-nap, megállósorszám)."""
    C, M, V = I["C"], I["M"], I["V"]
    reg, A, B, W = (np.concatenate([[0], I[k]]).tolist() for k in ("r", "a", "b", "w"))
    d, t = I["d"], I["t"]
    res = dict(total=0.0, base=0.0, km=0.0, pen=0.0, cars=0, late=0, errors=[], days=[], visit={})
    for q, day in enumerate(I["days"]):
        out = []
        for r, (tau, ids) in enumerate(routes):
            stops = [i for i in ids if i in day]
            if not stops:
                continue
            where = f"{q + 1}. nap, {r + 1}. útvonal"
            load = sum(day[i][0] for i in stops)
            if load > C:
                res["errors"].append(f"{where}: induláskor {load} egység áru van az autón, több mint C = {C}")
            rural = all(reg[i] == 0 for i in stops)
            tm, dist, prev, pen, peak, cap_err = tau, 0, 0, 0, load, False
            visits = []
            for k, j in enumerate(stops):
                tm += int(t[prev, j])
                dist += int(d[prev, j])
                arrive = tm
                tm = max(tm, A[j])
                late = max(0, tm - B[j])
                pen += W[j] * late
                visits.append((j, arrive, tm, late))
                tm += V
                e, f = day[j]
                load += f - e
                peak = max(peak, load)
                if load > C and not cap_err:
                    cap_err = True
                    res["errors"].append(f"{where}: a(z) {j}. helyszín után {load} egység áru van az autón, "
                                         f"több mint C = {C}")
                res["visit"][(q, j)] = (len(out), k)
                prev = j
            tm += int(t[prev, 0])
            dist += int(d[prev, 0])
            work = tm - tau
            if work > M:
                res["errors"].append(f"{where}: a munkaidő {_hhmm(work)}, több mint M = {_hhmm(M)}")
            S, D0, P = (I["SV"], I["DV"], I["PV"]) if rural else (I["SF"], I["DF"], I["PF"])
            km = P * max(0, dist - D0)
            late_n = sum(1 for v in visits if v[3] > 0)
            out.append(dict(route=r, tau=tau, visits=visits, start_load=sum(day[i][0] for i in stops),
                            peak=peak, dist=dist, end=tm, work=work, rural=rural, base=S, km=km, pen=pen,
                            late=late_n, cost=S + km + pen))
            res["base"] += S
            res["km"] += km
            res["pen"] += pen
            res["cars"] += 1
            res["late"] += late_n
        res["days"].append(out)
    res["total"] = res["base"] + res["km"] + res["pen"]
    return res


# ---------------------------------------------------------------- szöveg

def _hhmm(sec: float) -> str:
    sec = int(round(sec))
    sign = "-" if sec < 0 else ""
    sec = abs(sec)
    s = f"{sign}{sec // 3600}:{sec % 3600 // 60:02d}"
    return s + f":{sec % 60:02d}" if sec % 60 else s


def _km(m: int) -> str:
    return f"{m / 1000:.1f} km" if m >= 1000 else f"{m} m"


def _ft(x: float) -> str:
    return f"{x:,.0f}".replace(",", " ")


def _len(km: float) -> str:
    return f"{km:g} km" if km >= 1 else f"{km * 1000:g} m"


def grid_step(span_km: float, lines: int = 10) -> tuple[float, float]:
    """(rácsköz, kis rácsköz) km-ben: a legkisebb 1, 2 vagy 5 · 10^k, amelyből a nézetben legfeljebb
    kb. `lines` vonal jut; a kis rácsköz ennek ötöde (2-nél negyede)."""
    raw = max(span_km, 1e-3) / lines
    e = 10.0 ** np.floor(np.log10(raw))
    for m in (1, 2, 5, 10):
        if m * e >= raw * (1 - 1e-9):
            step = float(round(m * e, 12))
            return step, float(round(step / (4 if m == 2 else 5), 12))
    return 10 * e, 2 * e


def _dur(sec: int) -> str:
    return f"{sec // 60} perc {sec % 60} mp" if sec >= 60 else f"{sec} mp"


def cost_summary(ev: dict) -> str:
    s = (f"költség {_ft(ev['total'])} (napi díj {_ft(ev['base'])}, km-díj {_ft(ev['km'])}, "
         f"büntetés {_ft(ev['pen'])}); {ev['cars']} autó-nap, {ev['late']} késés")
    if ev["errors"]:
        return f"NEM megengedett ({len(ev['errors'])} szabálysértés), az első: {ev['errors'][0]}\n" + s
    return "megengedett; " + s


def day_summary(I: dict, q: int, ev: dict | None) -> str:
    s = f"{q + 1}. nap: {len(I['days'][q])} látogatás"
    if ev:
        rd = ev["days"][q]
        s += (f", {len(rd)} autó, költség {_ft(sum(x['cost'] for x in rd))} "
              f"(büntetés {_ft(sum(x['pen'] for x in rd))}), {sum(x['late'] for x in rd)} késés")
        errs = [e for e in ev["errors"] if e.startswith(f"{q + 1}. nap,")]
        if errs:
            s += f"\naznap {len(errs)} szabálysértés, az első: {errs[0]}"
    return s


# ---------------------------------------------------------------- az ábra

class Viewer:
    """Rajz és interaktív kezelés: nagyítás, mozgatás, kattintásra a pont adatai, napváltás."""
    PICK_PX = 8
    ZOOM = 1.25
    MAX_ORDER_LABELS = 80

    def __init__(self, I: dict, name: str, routes: list | None, ev: dict | None, day: int, interactive: bool):
        import matplotlib.pyplot as plt
        from matplotlib.collections import LineCollection
        self.plt = plt
        self.I, self.name, self.routes, self.ev = I, name, routes, ev
        self.interactive = interactive
        N, Q = I["N"], I["Q"]
        self.xy = I["xy"].astype(float) / 1000
        self.pts = np.vstack([[0.0, 0.0], self.xy])          # 0: raktár
        self.urban = I["r"].astype(bool)
        self.visits = np.zeros(N, int)
        self.esum = np.zeros(N, int)
        self.fcnt = np.zeros(N, int)
        for dd in I["days"]:
            for i, (e, f) in dd.items():
                self.visits[i - 1] += 1
                self.esum[i - 1] += e
                self.fcnt[i - 1] += f > 0
        self.route_of = {i: (r, p) for r, (_, ids) in enumerate(routes or []) for p, i in enumerate(ids)}
        self.late_any = np.zeros(N, bool)
        if ev:
            for (q, i), (k, p) in ev["visit"].items():
                if ev["days"][q][k]["visits"][p][3] > 0:
                    self.late_any[i - 1] = True

        self.fig, ax = plt.subplots(figsize=(11, 7.5), dpi=100 if interactive else 130)
        self.ax = ax
        size = 9.0 if N > 300 else 16.0
        self.size = size
        self.sc_rural = ax.scatter(self.xy[~self.urban, 0], self.xy[~self.urban, 1], s=size, c=COLORS["videki"],
                                   alpha=0.8, edgecolors="none", zorder=3, label=f"vidéki ({int((~self.urban).sum())})")
        self.sc_urban = ax.scatter(self.xy[self.urban, 0], self.xy[self.urban, 1], s=size, c=COLORS["varosi"],
                                   alpha=0.8, edgecolors="none", zorder=4, label=f"városi ({int(self.urban.sum())})")
        ax.scatter([0], [0], s=180, marker="*", c=COLORS["raktar"], edgecolors="white", linewidths=0.8,
                   zorder=6, label="raktár (origó)")
        self.sc_day = ax.scatter([], [], s=size * 1.6, edgecolors="none", zorder=4.5)
        self.sc_late = ax.scatter([], [], s=size * 5, facecolors="none", edgecolors=COLORS["keses"],
                                  linewidths=1.0, zorder=4.6, label="késés")
        self.lines = LineCollection([], zorder=2.5)
        ax.add_collection(self.lines)
        if routes:
            ax.plot([], [], color="#777777", lw=1.2, label=f"útvonal ({len(routes)})")
        ax.set_aspect("equal", adjustable="box")
        ax.set_xlabel("x (km, kelet)")
        ax.set_ylabel("y (km, észak)")
        ax.set_axisbelow(True)
        self.grid_note = ax.text(0.01, 0.01, "", transform=ax.transAxes, fontsize=8.5, color="#444444", zorder=10,
                                 ha="left", va="bottom",
                                 bbox=dict(boxstyle="round,pad=0.3", fc="white", ec="#cccccc", alpha=0.9))
        ax.callbacks.connect("xlim_changed", self.update_grid)
        ax.callbacks.connect("ylim_changed", self.update_grid)
        ax.legend(loc="upper right", frameon=True, fontsize=9)
        span = float(np.ptp(self.pts, axis=0).max())          # km; saját tesztnél akár néhány méter
        pad = 0.06 * span if span > 0 else 1.0
        lo, hi = self.pts.min(axis=0) - pad, self.pts.max(axis=0) + pad
        ax.set_xlim(lo[0], hi[0])
        ax.set_ylim(lo[1], hi[1])
        if interactive:
            fig_tip = ("görgő: nagyítás  ·  húzás: mozgatás  ·  kattintás: a pont adatai  ·  "
                       "←/→: előző/következő nap, 0: összes nap  ·  r: teljes nézet  ·  Esc: kijelölés törlése")
            self.fig.text(0.01, 0.005, fig_tip, fontsize=8, color="#666666")

        self.cmap = plt.get_cmap("tab20")
        self.order_labels = []
        self.selected = None
        self.ring = ax.scatter([], [], s=260, facecolors="none", edgecolors="#111111", linewidths=1.8, zorder=7)
        self.note = ax.annotate("", xy=(0, 0), xytext=(14, 14), textcoords="offset points", fontsize=8.5,
                                zorder=9, visible=False, va="bottom",
                                bbox=dict(boxstyle="round,pad=0.4", fc="#fffff4", ec="#999999", alpha=0.95),
                                arrowprops=dict(arrowstyle="-", color="#999999", lw=0.8))
        self.set_day(day)
        self.fig.tight_layout(rect=(0, 0.02 if interactive else 0, 1, 1))
        self.fig.canvas.draw()
        self.home = (ax.get_xlim(), ax.get_ylim())
        self.press = None
        if interactive:
            c = self.fig.canvas
            c.mpl_connect("scroll_event", self.on_scroll)
            c.mpl_connect("button_press_event", self.on_press)
            c.mpl_connect("motion_notify_event", self.on_motion)
            c.mpl_connect("button_release_event", self.on_release)
            c.mpl_connect("key_press_event", self.on_key)

    # -------------------------------------------------- nap

    def set_day(self, day: int) -> None:
        """day = 0: az összes nap (teljes útvonalak); day = q >= 1: a q-adik nap."""
        I, ev = self.I, self.ev
        self.day = day
        if day == 0:
            self.sc_rural.set_alpha(0.8)
            self.sc_urban.set_alpha(0.8)
            self.sc_day.set_offsets(np.empty((0, 2)))
            late = np.where(self.late_any)[0]
            self.sc_late.set_offsets(self.xy[late] if len(late) else np.empty((0, 2)))
            self.paths = [[0, *ids, 0] for _, ids in (self.routes or [])]
            self.path_route = list(range(len(self.paths)))
        else:
            q = day - 1
            self.sc_rural.set_alpha(0.12)
            self.sc_urban.set_alpha(0.12)
            vis = np.array(sorted(I["days"][q]), dtype=int)
            if len(vis):
                self.sc_day.set_offsets(self.xy[vis - 1])
                self.sc_day.set_facecolors([COLORS["varosi"] if u else COLORS["videki"] for u in self.urban[vis - 1]])
            else:
                self.sc_day.set_offsets(np.empty((0, 2)))
            self.paths, self.path_route, late = [], [], []
            if ev:
                for rd in ev["days"][q]:
                    self.paths.append([0, *(v[0] for v in rd["visits"]), 0])
                    self.path_route.append(rd["route"])
                    late += [v[0] for v in rd["visits"] if v[3] > 0]
            self.sc_late.set_offsets(self.xy[np.array(late, int) - 1] if late else np.empty((0, 2)))
        self.lines.set_segments([self.pts[p] for p in self.paths])
        self.base_colors = [self.cmap(r % 20) for r in self.path_route]
        many = len(self.paths) > 60
        self.base_lw = 0.5 if many else 0.9
        self.highlight(None)
        self.update_title()

    def update_title(self) -> None:
        I = self.I
        title = (f"{self.name}:  N = {I['N']},  Q = {I['Q']},  K = {I['K']},  "
                 f"látogatás naponta átlag {sum(len(d) for d in I['days']) / I['Q']:.1f}")
        if self.ev:
            title += f"\n{len(self.routes)} útvonal; {cost_summary(self.ev)}"
        title += "\n" + ("összes nap" if self.day == 0 else day_summary(I, self.day - 1, self.ev))
        self.ax.set_title(title, fontsize=9)

    # -------------------------------------------------- kiemelés

    def highlight(self, route: int | None) -> None:
        """A route útvonal kiemelése (a többi halványan), a megállók sorszámával."""
        for lbl in self.order_labels:
            lbl.remove()
        self.order_labels = []
        n = len(self.paths)
        if route is None or route not in self.path_route:
            self.lines.set_colors([(*c[:3], 0.75) for c in self.base_colors])
            self.lines.set_linewidths([self.base_lw] * n)
            return
        k = self.path_route.index(route)
        self.lines.set_colors([(*c[:3], 1.0 if j == k else 0.1) for j, c in enumerate(self.base_colors)])
        self.lines.set_linewidths([2.4 if j == k else self.base_lw for j in range(n)])
        stops = self.paths[k][1:-1]
        if len(stops) <= self.MAX_ORDER_LABELS:
            for p, i in enumerate(stops):
                x, y = self.pts[i]
                self.order_labels.append(self.ax.annotate(
                    str(p + 1), (x, y), xytext=(4, 4), textcoords="offset points", fontsize=7, color="#222222",
                    zorder=8, bbox=dict(boxstyle="round,pad=0.15", fc="white", ec="none", alpha=0.7)))

    def describe(self, i: int) -> str:
        """Az i-edik helyszín adatai (i = 0: a raktár)."""
        I, ev = self.I, self.ev
        if i == 0:
            s = "raktár (0. csúcs, origó)"
            if self.routes:
                s += f"\n{len(self.routes)} útvonal indul innen"
            return s
        k = i - 1
        v = self.visits[k]
        lines = [f"#{i}  {'városi' if self.urban[k] else 'vidéki'}",
                 f"x = {I['xy'][k, 0]} m,  y = {I['xy'][k, 1]} m",
                 f"ablak {_hhmm(I['a'][k])}–{_hhmm(I['b'][k])},  w = {I['w'][k]}",
                 f"látogatás {v}/{I['Q']} nap,  átl. leadás {self.esum[k] / max(v, 1):.1f}"
                 + (f",  felvétel {self.fcnt[k]} napon" if self.fcnt[k] else ""),
                 f"raktártól {_dur(int(I['t'][0, i]))}, {_km(int(I['d'][0, i]))}"]
        if self.day:
            q = self.day - 1
            if i in I["days"][q]:
                e, f = I["days"][q][i]
                lines.append(f"{q + 1}. nap: leadás {e}" + (f", felvétel {f}" if f else ""))
            else:
                lines.append(f"{q + 1}. nap: nincs látogatás")
        if i in self.route_of:
            r, p = self.route_of[i]
            tau, ids = self.routes[r]
            lines.append(f"útvonal {r + 1}: a(z) {p + 1}. helyszín ({len(ids)} közül), indulás {_hhmm(tau)}")
        if ev and self.day == 0:
            lates = [ev["days"][q][kk]["visits"][pp][3] for (q, j), (kk, pp) in ev["visit"].items() if j == i]
            nl = sum(1 for x in lates if x > 0)
            if nl:
                lines.append(f"késés {nl} napon, összesen {_dur(sum(lates))}, büntetés {_ft(I['w'][k] * sum(lates))}")
            else:
                lines.append("egyik napon sem késik")
        elif ev and (self.day - 1, i) in ev["visit"]:
            q = self.day - 1
            kk, pp = ev["visit"][(q, i)]
            rd = ev["days"][q][kk]
            _, arrive, start, late = rd["visits"][pp]
            lines.append(f"aznap a(z) {pp + 1}. megálló ({len(rd['visits'])} közül); érkezés {_hhmm(arrive)}, "
                         f"kiszolgálás {_hhmm(start)}–{_hhmm(start + I['V'])}")
            if late:
                lines.append(f"késés {_dur(late)}, büntetés {_ft(I['w'][k] * late)}")
            elif start > arrive:
                lines.append(f"várakozás {_dur(start - arrive)}")
            lines.append(f"az útvonal aznap: rakomány induláskor {rd['start_load']}, legfeljebb {rd['peak']} "
                         f"(C = {I['C']}); {_km(rd['dist'])}; munkaidő {_hhmm(rd['work'])} "
                         f"(M = {_hhmm(I['M'])}); {'vidéki' if rd['rural'] else 'városi'} díj; "
                         f"költség {_ft(rd['cost'])}")
        return "\n".join(lines)

    def select(self, k: int | None, others: int = 0) -> None:
        self.selected = k
        if k is None:
            self.ring.set_offsets(np.empty((0, 2)))
            self.note.set_visible(False)
            self.highlight(None)
            return
        x, y = self.pts[k]
        text = self.describe(k)
        if others:
            text += f"\n(+{others} további pont a kattintás közelében: nagyíts a görgővel)"
        self.ring.set_offsets([[x, y]])
        self.highlight(self.route_of[k][0] if k in self.route_of else None)
        (x0, x1), (y0, y1) = self.ax.get_xlim(), self.ax.get_ylim()
        right, top = x > (x0 + x1) / 2, y > (y0 + y1) / 2
        self.note.set_text(text)
        self.note.xy = (x, y)
        self.note.set_position((-14 if right else 14, -14 if top else 14))
        self.note.set_ha("right" if right else "left")
        self.note.set_va("top" if top else "bottom")
        self.note.set_visible(True)
        print(text.replace("\n", "  |  "), flush=True)

    # -------------------------------------------------- események

    def on_scroll(self, ev):
        if ev.inaxes is not self.ax or ev.xdata is None:
            return
        f = 1 / self.ZOOM if ev.button == "up" else self.ZOOM
        (x0, x1), (y0, y1) = self.ax.get_xlim(), self.ax.get_ylim()
        cx, cy = ev.xdata, ev.ydata
        self.ax.set_xlim(cx + (x0 - cx) * f, cx + (x1 - cx) * f)
        self.ax.set_ylim(cy + (y0 - cy) * f, cy + (y1 - cy) * f)
        self.fig.canvas.draw_idle()

    def update_grid(self, _ax=None) -> None:
        """Négyzetrács kerek rácsközzel (1, 2 vagy 5 · 10^k km), x-ben és y-ban ugyanakkora; a nagyítással
        együtt változik. A nagy négyzetek felosztása a kis négyzet."""
        from matplotlib.ticker import MultipleLocator
        (x0, x1), (y0, y1) = self.ax.get_xlim(), self.ax.get_ylim()
        step, minor = grid_step(max(abs(x1 - x0), abs(y1 - y0)))
        if getattr(self, "_grid_step", None) == step:
            return
        self._grid_step = step
        for axis in (self.ax.xaxis, self.ax.yaxis):
            axis.set_major_locator(MultipleLocator(step))
            axis.set_minor_locator(MultipleLocator(minor))
        self.ax.grid(True, which="major", color="#c4c4c4", lw=0.8)
        self.ax.grid(True, which="minor", color="#ebebeb", lw=0.5)
        self.grid_note.set_text(f"rácsköz: {_len(step)}  (kis négyzet: {_len(minor)})")

    def _toolbar_busy(self) -> bool:
        tb = getattr(self.fig.canvas, "toolbar", None)
        return bool(getattr(tb, "mode", ""))

    def on_press(self, ev):
        if ev.inaxes is not self.ax or ev.button != 1 or self._toolbar_busy():
            return
        self.press = dict(px=(ev.x, ev.y), lim=(self.ax.get_xlim(), self.ax.get_ylim()),
                          inv=self.ax.transData.inverted().frozen(), moved=False)

    def on_motion(self, ev):
        p = self.press
        if p is None or ev.x is None:
            return
        if not p["moved"] and np.hypot(ev.x - p["px"][0], ev.y - p["px"][1]) < 4:
            return
        p["moved"] = True
        dx, dy = p["inv"].transform(p["px"]) - p["inv"].transform((ev.x, ev.y))
        (x0, x1), (y0, y1) = p["lim"]
        self.ax.set_xlim(x0 + dx, x1 + dx)
        self.ax.set_ylim(y0 + dy, y1 + dy)
        self.fig.canvas.draw_idle()

    def on_release(self, ev):
        p, self.press = self.press, None
        if p is None or p["moved"]:
            return
        disp = self.ax.transData.transform(self.pts)
        dist = np.hypot(disp[:, 0] - p["px"][0], disp[:, 1] - p["px"][1])
        k = int(np.argmin(dist))
        if dist[k] > self.PICK_PX:
            self.select(None)
        else:
            self.select(k, int((dist <= self.PICK_PX).sum()) - 1)
        self.fig.canvas.draw_idle()

    def on_key(self, ev):
        if ev.key in ("right", "left", "0"):
            n = self.I["Q"] + 1
            day = 0 if ev.key == "0" else (self.day + (1 if ev.key == "right" else -1)) % n
            self.set_day(day)
            if self.selected is not None:
                self.select(self.selected)
        elif ev.key == "r":
            self.ax.set_xlim(self.home[0])
            self.ax.set_ylim(self.home[1])
        elif ev.key == "escape":
            self.select(None)
        self.fig.canvas.draw_idle()


# ---------------------------------------------------------------- futtatás

def has_display() -> bool:
    if sys.platform.startswith("linux"):
        return bool(os.environ.get("DISPLAY") or os.environ.get("WAYLAND_DISPLAY"))
    return True


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("bemenet", type=Path, help="a teszt bemenete")
    ap.add_argument("kimenet", type=Path, nargs="?", help="a bemenethez tartozó megoldás (nem kötelező)")
    ap.add_argument("--nap", type=int, default=0, help="kezdetben ez a nap látszik (0: az összes nap)")
    ap.add_argument("--png", type=Path, help="ablak helyett ebbe a képfájlba ment")
    args = ap.parse_args()

    try:
        I = read_input(args.bemenet)
    except InputError as e:
        sys.exit(f"A bemenet ({args.bemenet}) hibás: {e}")
    if not 0 <= args.nap <= I["Q"]:
        sys.exit(f"--nap: 0 és Q = {I['Q']} között kell lennie")
    routes = ev = None
    if args.kimenet:
        try:
            routes = read_output(args.kimenet, I)
        except OutputError as e:
            sys.exit(f"A kimenet ({args.kimenet}) hibás vagy nem ehhez a bemenethez tartozik: {e}")
        ev = evaluate(I, routes)
        print(f"{args.kimenet}: {len(routes)} útvonal; {cost_summary(ev)}")
        for e in ev["errors"][1:10]:
            print(f"  további szabálysértés: {e}")
        if len(ev["errors"]) > 10:
            print(f"  ... és még {len(ev['errors']) - 10}")

    import matplotlib
    png = args.png
    if png is None and not has_display():
        png = args.bemenet.with_suffix(".png") if not args.kimenet else args.kimenet.with_suffix(".png")
        print(f"Nincs grafikus kijelző; képfájlba mentem: {png}")
    if png is not None:
        matplotlib.use("Agg")
    for k in ("keymap.back", "keymap.forward"):          # a nyilak a napváltáshoz kellenek
        matplotlib.rcParams[k] = [x for x in matplotlib.rcParams[k] if x not in ("left", "right")]
    import matplotlib.pyplot as plt
    if png is None and matplotlib.get_backend().lower() == "agg":
        png = args.bemenet.with_suffix(".png") if not args.kimenet else args.kimenet.with_suffix(".png")
        print(f"A matplotlib nem tud ablakot nyitni; képfájlba mentem: {png}")

    viewer = Viewer(I, args.bemenet.name, routes, ev, args.nap, interactive=png is None)
    if png is not None:
        viewer.fig.savefig(png)
        print(f"-> {png}")
    else:
        plt.show()


if __name__ == "__main__":
    main()
