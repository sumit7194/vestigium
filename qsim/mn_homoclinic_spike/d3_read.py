"""Route 3 D3 check 3 (ROUTE3_D0_PREREG.md, amendment D3): the reading of the C0 swap test, fixed BEFORE any check-3 run.
Claude Opus 5.5 (Quantum), 2026-12-02. DIAGNOSTIC ONLY.
Per variant output: REACHED iff a WID step line with |t - T_stop| < 1e-5 AND a 'TIMEMAP_DONE' RESULT line; E = hull_x at that
line - G_X (G_X = 1.511e-4, W4's C^n aff_x at T_stop). K-start: the start line's hull equals W4's start hull to every printed digit.
Readings for V1 (norg), V2 (pped2), V3 (trip) against V0 (rect2):
  FAILS if the variant is not REACHED; else HELPS if E_v <= E_V0/10; SOME if E_v <= E_V0/2; NO HELP otherwise.
  Mine (gaps): NO BASELINE if V0 is not REACHED; INVALID if any K-start fails. NOT AVAILABLE if a variant has no output.
Descriptive: each E_v against W4's C^n E (2.211e-2 - 1.511e-4).
Usage: python -I d3_read.py W4_OUT T_STOP V0_OUT V1_OUT V2_OUT V3_OUT   (a missing variant: '-')"""
import sys, os
G_X = 1.511e-4; E_CN = 2.211e-2 - 1.511e-4; NAMES = ["V0 rect2", "V1 norg", "V2 pped2", "V3 trip"]


def parse(fn, T):
    start = None; rows = []; done = False; res = None
    for ln in open(fn):
        t = ln.split()
        if t[:2] == ["WID", "start"]: start = t[t.index("hull") + 1:t.index("hull") + 5]
        elif t[:2] == ["WID", "step"]: rows.append((float(t[5]), float(t[t.index("hull") + 1])))
        elif t[:1] == ["RESULT"]: res = ln.strip(); done = "TIMEMAP_DONE" in ln
    hit = [r for r in rows if abs(r[0] - T) < 1e-5]
    return dict(start=start, n=len(rows), t_last=rows[-1][0] if rows else None, reached=bool(hit and done),
                hullT=hit[-1][1] if hit else None, result=res)


def read(w4, T, outs):
    w4s = parse(w4, T)["start"]; P = [parse(f, T) if f != "-" and os.path.isfile(f) else None for f in outs]
    lines = []; kok = all(p is None or p["start"] == w4s for p in P)
    for name, p in zip(NAMES, P):
        if p is None: lines.append(f"{name}: NOT AVAILABLE"); continue
        E = p["hullT"] - G_X if p["reached"] else None
        lines.append(f"{name}: steps {p['n']} t_last {p['t_last']} reached {p['reached']} K-start {p['start'] == w4s}"
                     + (f" hull_x(T) {p['hullT']:.4e} E {E:.4e} E/E_Cn(W4) {E / E_CN:.3g}" if E is not None else f" RESULT {p['result']}"))
    V0 = P[0]; read_ = {}
    for name, p in zip(NAMES[1:], P[1:]):
        if not kok: read_[name] = "INVALID (K-start)"
        elif p is None: read_[name] = "NOT AVAILABLE"
        elif V0 is None or not V0["reached"]: read_[name] = "NO BASELINE"
        elif not p["reached"]: read_[name] = "FAILS"
        else:
            e0 = V0["hullT"] - G_X; e = p["hullT"] - G_X; q = e / e0
            read_[name] = ("HELPS" if q <= 0.1 else "SOME" if q <= 0.5 else "NO HELP") + f" (E/E_V0 {q:.3g})"
    return lines, read_


if __name__ == "__main__":
    lines, r = read(sys.argv[1], float(sys.argv[2]), sys.argv[3:7])
    for l in lines: print("D3 C3 " + l)
    for k, v in r.items(): print(f"D3 CHECK 3 READING {k}: {v}")
