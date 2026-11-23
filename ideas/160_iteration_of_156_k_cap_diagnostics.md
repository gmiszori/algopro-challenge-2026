# 160 – K-cap diagnostics: request bank and the K < N code path

- **Parent:** 156
- **Date:** 2026-11-23

## Idea

The leader's typical draw is ahead of ours on the K-capped / K-limited tests (21 +0.13, 12 +0.05, 7 +0.04;
comparison of 2026-11-22). Two structural hypotheses, checked before any code:
1. **Request bank** (Ropke & Pisinger): under a binding cap, removed customers that fit nowhere would make the
   R&R move fail; a penalised pool of unassigned customers would keep the search moving.
2. **The K < N path itself**: when K < N the solver uses other starts (capped insertion, DP split) and another
   fleet rule, even when the cap does not bind in the end (t12 7 of 11 routes, t18 13 of 22, the test-7 proxy
   4–5 of 10). If that path is worse than the K = N path on slack caps, run the K = N algorithm whenever its
   start fits K.

## Why

On test 7 we end at ≈ 13.84M in every draw while most top teams reach ≈ 13.79M: a deterministic miss on a
110-customer instance suggests a structural restriction rather than search luck.

## Expected effect

1. Many failed reinsertions on a capped proxy (r21 at K = 23); 2. the K = N copy of a slack-cap instance
clearly cheaper than the original.

## Implementation notes

1. Counter in `reinsert` (calls, returns false), r21k23 (`build/x155`), judge-level fixed work, seed 1.
2. Copies of g07, t12, t18 with K = N (`build/x159/kn.sh`), judge-level fixed work, seeds 101–116 / 101–108;
   cost checked against the original instance.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (analysis only; solver `a1768b8`).
- **Results:**
  1. r21 K = 23: 382,466 reinsertions, **4** failed (21,742 iterations, 23 routes). The cap does not block
     reinsertions; it only stops new routes.
  2. K = N copy vs original (negative = the K = N copy is cheaper):

     | Instance | Seeds | Diff | t | Routes |
     |---|---:|---:|---:|---|
     | g07 (K 10) | 16 | −0.168% (se 0.127) | −1.3 | 4–5 both |
     | t12 (K 11) | 8 | −0.146% (se 0.296) | −0.5 | 7–8 both |
     | t18 (K 22) | 8 | −0.004% (se 0.218) | −0.0 | 12–14 both |

     The g07 proxy is not converged (seed sd 0.37%), unlike our judge draws of test 7.
- **Verdict:** failed (both hypotheses rejected).
- **Lessons:** a request bank has nothing to do under our caps; the K < N path is not measurably worse when the
  cap is slack. The test-7 / test-12 gap is not reproduced by our proxies, and the judge tests may not be used to
  find it (rule 7.1).
