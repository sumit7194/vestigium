"""Route 3 D0, amendment A2b: the grade of Neon's P1 hypothesis from a diag pass's WID lines (rule fixed before the data).
Usage: python3 -I d0_grade_p1.py DIAG_OUT [T_STOP]
Reads only "WID step ..." lines (not "WID start", not WIDPOINCARE). Prints the inputs of every test and one verdict line:
"GRADE RIGHT | WRONG | CANT_TELL (reason)". Components: 0 x, 1 y, 2 p_x, 3 p_y. Logs are natural logs.
"""
import math, sys


def parse(fn):
    rows = []
    for line in open(fn):
        t = line.split()
        if len(t) < 3 or t[0] != "WID" or t[1] != "step":
            continue
        d = {"step": int(t[3]), "t": float(t[5]), "h": float(t[7])}
        i = t.index("hull"); d["hull"] = [float(v) for v in t[i + 1:i + 5]]
        i = t.index("aff"); d["aff"] = [float(v) for v in t[i + 1:i + 5]]
        i = t.index("exc"); d["exc"] = [float(v) for v in t[i + 1:i + 5]]
        d["J"] = {}
        for j, tok in enumerate(t):
            if tok.startswith("J") and tok[1:].isdigit():
                d["J"][int(tok[1:])] = (float(t[j + 2]), float(t[j + 4]))   # J<k> w W mag M
        rows.append(d)
    return rows


def lsq_slope(xs, ys):
    n = len(xs); mx = sum(xs) / n; my = sum(ys) / n
    sxx = sum((x - mx) ** 2 for x in xs)
    return sum((x - mx) * (y - my) for x, y in zip(xs, ys)) / sxx if sxx > 0 else float("nan")


def grade(rows, tstop=None):
    out = []
    if len(rows) < 8:
        return out, "CANT_TELL (fewer than 8 WID step lines)"
    iref = next((i for i, r in enumerate(rows) if r["t"] >= 5.0), None)
    if iref is None:
        return out, "CANT_TELL (no WID step with t >= 5)"
    ref = rows[iref]
    comps = [c for c in range(4) if ref["exc"][c] > 0.0]      # printed %.3e: 0.000e+00 means below print precision
    out.append(f"t_ref {ref['t']:.6f} (step {ref['step']}); exc(t_ref) {ref['exc']}; components used {comps}"
               + (f"; DROPPED {[c for c in range(4) if c not in comps]} (exc 0 at t_ref)" if len(comps) < 4 else ""))
    if not comps:
        return out, "CANT_TELL (every exc_i(t_ref) is 0)"
    post = rows[iref:]
    E = [max(r["exc"][c] / ref["exc"][c] for c in comps) for r in post]
    # step collapse: h < 0.1 h_med, h_med = median h over the first half of ALL step lines. A final step landing exactly
    # on T_stop (shortened by construction) is not a collapse.
    half = rows[:max(1, len(rows) // 2)]; hs = sorted(r["h"] for r in half)
    h_med = hs[len(hs) // 2] if len(hs) % 2 else 0.5 * (hs[len(hs) // 2 - 1] + hs[len(hs) // 2])
    def landed(r): return tstop is not None and abs(r["t"] - tstop) < 1e-6
    icol = next((i for i, r in enumerate(rows) if r["h"] < 0.1 * h_med and not landed(r)), None)
    out.append(f"h_med {h_med:.3e}; first collapse (h < {0.1 * h_med:.3e}): "
               + ("none" if icol is None else f"step {rows[icol]['step']} t {rows[icol]['t']:.6f} h {rows[icol]['h']:.3e}"))
    # windows over the post-t_ref step lines, by count
    n = len(post); lo, hi = n // 4, max(n // 4 + 2, (3 * n) // 4)
    mid = post[lo:hi]; lmid = [math.log(e) for e in E[lo:hi]]
    slope = lsq_slope([r["t"] for r in mid], lmid)
    k10 = max(2, math.ceil(0.1 * n)); last = post[n - k10:]; Elast = E[n - k10:]
    rate_last = (math.log(Elast[-1]) - math.log(Elast[0])) / (last[-1]["t"] - last[0]["t"]) if last[-1]["t"] > last[0]["t"] else float("nan")
    out.append(f"post-t_ref lines {n}; middle 50% = lines {lo}..{hi - 1}: slope of ln E vs t {slope:.4e}; "
               f"last 10% = last {k10} lines (t {last[0]['t']:.4f}..{last[-1]['t']:.4f}): mean ln-growth rate {rate_last:.4e}")
    L = rows[-1]
    out.append(f"last WID: step {L['step']} t {L['t']:.6f} h {L['h']:.3e} hull {L['hull']} aff {L['aff']} exc {L['exc']}; E_last {E[-1]:.4e}")
    jg = {k: (L['J'][k][0] / ref['J'][k][0] if ref['J'].get(k, (0,))[0] > 0 else float('inf')) for k in L['J']}
    out.append("J width growth from t_ref: " + ", ".join(f"J{k} {ref['J'][k][0]:.3e} -> {L['J'][k][0]:.3e} (x{g:.3g})" for k, g in jg.items()))
    # RIGHT: (a) no collapse before the last-10% window, (b) slope > 0 and rate_last >= 2 slope, (c) position hull mostly non-affine
    first_last_idx = iref + n - k10
    a = icol is None or icol >= first_last_idx
    b = slope > 0 and rate_last >= 2 * slope
    c = L["exc"][0] >= 0.5 * L["hull"][0] or L["exc"][1] >= 0.5 * L["hull"][1]
    # WRONG: (d) collapse with exc_x < aff_x and exc_y < aff_y at that step, (e) E_last < 10 while some J_k width grew >= 10x
    d = icol is not None and rows[icol]["exc"][0] < rows[icol]["aff"][0] and rows[icol]["exc"][1] < rows[icol]["aff"][1]
    e = E[-1] < 10 and any(g >= 10 for g in jg.values())
    out.append(f"tests: (a) {a} (b) {b} (c) {c} | (d) {d} (e) {e}")
    right, wrong = a and b and c, d or e
    if right and wrong:
        return out, "CANT_TELL (both RIGHT (a-c) and WRONG (" + ("d" if d else "") + ("e" if e else "") + ") criteria hold)"
    if right:
        return out, "RIGHT"
    if wrong:
        return out, "WRONG (" + ", ".join(x for x, v in (("d", d), ("e", e)) if v) + ")"
    return out, "CANT_TELL (RIGHT fails at " + ", ".join(x for x, v in (("a", a), ("b", b), ("c", c)) if not v) + "; neither (d) nor (e))"


if __name__ == "__main__":
    rows = parse(sys.argv[1]); ts = float(sys.argv[2]) if len(sys.argv) > 2 else None
    lines, verdict = grade(rows, ts)
    print(f"WID step lines {len(rows)}")
    for l in lines:
        print(l)
    print("GRADE", verdict)
