"""Route 3 D2-W4 (ROUTE3_D0_PREREG.md, amendment D2-W4): the LAW reading of the W4 pass (w = 1e-4), fixed BEFORE the
W4 run. Claude Opus 5.5 (Quantum), 2026-12-02. DIAGNOSTIC ONLY. The rule is the Bridge's; SPLIT and UNREADABLE are mine
(they cover cases the Bridge's three outcomes leave open).
  base = d2_read.read (COMPLETES / FAILS t_f / UNREADABLE, unchanged).
  t_x  = t of the FIRST WID step line with hull_x >= 0.1 (None if never).
  LAW UNREADABLE   base is UNREADABLE.
  LAW FAILS-LATE   base COMPLETES, or t_f > 250.
  LAW FAILS-EARLY  t_f < 185.
  LAW HOLDS        185 <= t_f <= 250 AND t_x in [170, 220].
  LAW SPLIT        185 <= t_f <= 250 but t_x outside [170, 220] or never reached (mine: the Bridge's rule is silent here).
Descriptive (not part of the reading): least-squares slope of ln exc_x against t on the WID step lines in each 25-unit
window [100,125), [125,150), ... cut at t_x (lines with t < t_x only; to the last line if t_x is None); n < 2 -> "n/a".
Usage: python -I d2w4_read.py DIAG_OUT T_STOP"""
import sys, math, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import d2_read

LO_X, HI_X, LO_F, HI_F, XCROSS = 170.0, 220.0, 185.0, 250.0, 0.1


def rows(fn):
    R = []
    for ln in open(fn):
        t = ln.split()
        if t[:2] == ["WID", "step"]:
            R.append((float(t[5]), float(t[t.index("hull") + 1]), float(t[t.index("exc") + 1])))
    return R


def slope(pts):
    pts = [(t, math.log(e)) for t, e in pts if e > 0]
    if len(pts) < 2: return None, len(pts)
    n = len(pts); mt = sum(p[0] for p in pts) / n; my = sum(p[1] for p in pts) / n
    sxx = sum((p[0] - mt) ** 2 for p in pts)
    if sxx == 0: return None, n
    return sum((p[0] - mt) * (p[1] - my) for p in pts) / sxx, n


def read(fn, tstop):
    base = d2_read.read(fn, tstop); R = rows(fn)
    tx = next((t for t, h, e in R if h >= XCROSS), None)
    if base.startswith("D2 READING UNREADABLE"): law = "LAW UNREADABLE"
    elif base.startswith("D2 READING COMPLETES"): law = "LAW FAILS-LATE (COMPLETES)"
    else:
        tf = R[-1][0] if R else float("nan")
        if tf > HI_F: law = f"LAW FAILS-LATE (t_f {tf:.3f} > {HI_F:g})"
        elif tf < LO_F: law = f"LAW FAILS-EARLY (t_f {tf:.3f} < {LO_F:g})"
        elif tx is not None and LO_X <= tx <= HI_X: law = f"LAW HOLDS (t_f {tf:.3f} in [{LO_F:g}, {HI_F:g}], t_x {tx:.3f} in [{LO_X:g}, {HI_X:g}])"
        else: law = f"LAW SPLIT (t_f {tf:.3f} in [{LO_F:g}, {HI_F:g}] but t_x {'never' if tx is None else f'{tx:.3f}'} not in [{LO_X:g}, {HI_X:g}])"
    end = tx if tx is not None else (R[-1][0] + 1e-9 if R else 100.0)
    win = []; a = 100.0
    while a < end:
        b = min(a + 25.0, end); s, n = slope([(t, e) for t, h, e in R if a <= t < b])
        win.append(f"[{a:g},{b:.3f}) n {n} slope {'n/a' if s is None else f'{s:.4f}'}"); a += 25.0
    return base, tx, law, win


if __name__ == "__main__":
    base, tx, law, win = read(sys.argv[1], float(sys.argv[2]))
    print(base); print(f"W4 t_x (first hull_x >= 0.1): {'never' if tx is None else f'{tx:.6f}'}")
    print("W4 descriptive slopes of ln exc_x (25-unit windows from t 100 to t_x): " + ("; ".join(win) if win else "none (t_x <= 100 or no lines)"))
    print("D2-W4 READING " + law)
