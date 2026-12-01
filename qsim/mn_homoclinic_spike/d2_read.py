"""Route 3 D2 (ROUTE3_D0_PREREG.md, amendment D2): the reading of one full-return diag pass, fixed BEFORE any D2 run.
Claude Opus 5.5 (Quantum), 2026-12-02. DIAGNOSTIC ONLY.
COMPLETES: a WID step line with |t - T_stop| < 1e-5 AND a WIDEND line. Report max over WID step lines of exc_x/hull_x
           (with its t) and exc_x/hull_x at the T_stop line; the RESULT line (Poincare step) is reported descriptively.
FAILS:     no such line, and a RESULT ... REFUSED_OR_ERROR line: t_f = the last WID step t, and the error text.
UNREADABLE: anything else (e.g. no RESULT line).
Usage: python -I d2_read.py DIAG_OUT T_STOP   (prints one line "D2 READING <COMPLETES|FAILS|UNREADABLE> ...")"""
import sys


def read(fn, tstop):
    rows = []; widend = False; result = None
    for ln in open(fn):
        t = ln.split()
        if t[:2] == ["WID", "step"]:
            hx = float(t[t.index("hull") + 1]); ex = float(t[t.index("exc") + 1]); rows.append((float(t[5]), ex, hx))
        elif t[:1] == ["WIDEND"]: widend = True
        elif t[:1] == ["RESULT"]: result = ln.strip()
    hit = [r for r in rows if abs(r[0] - tstop) < 1e-5]
    if hit and widend:
        rat = [(e / h if h > 0 else float("nan"), t) for t, e, h in rows]; m = max(rat)
        return f"D2 READING COMPLETES steps {len(rows)}; max_t exc_x/hull_x {m[0]:.4e} at t {m[1]:.6f}; at T_stop {hit[-1][1] / hit[-1][2]:.4e} (exc_x {hit[-1][1]:.3e}, hull_x {hit[-1][2]:.3e}); RESULT: {result}"
    if result and "REFUSED_OR_ERROR" in result:
        tf = rows[-1][0] if rows else float("nan")
        return f"D2 READING FAILS t_f {tf:.6f} (step lines {len(rows)}); error: {result}"
    return f"D2 READING UNREADABLE (step lines {len(rows)}, WIDEND {widend}, RESULT {result})"


if __name__ == "__main__":
    print(read(sys.argv[1], float(sys.argv[2])))
