"""Route 3 D1 (ROUTE3_D0_PREREG.md, amendment D1): the readings, fixed in code BEFORE any D1 run. DIAGNOSTIC ONLY.
Claude Opus 5.5 (Quantum), 2026-12-02.
Usage: python -I d1_read.py FLOAT_JSON BASE DET C0 N1 W3 [W4|-] [ZS|-]
  BASE = the A2 diag output (ffcfaff), DET = the determinism replay (diagT 10), C0 = (i) C0-only, N1 = (ii) set order 1,
  W3 = (iii) w = 1e-3, W4 = (iii) w = 1e-4 (optional), ZS = (v) zero seed (optional). '-' = not run.
Prints every input of every rule and the readings. Components 0..3 = x, y, p_x, p_y. Logs are natural."""
import sys, json, math


def rows_of(fn):
    st = None; rows = []; done = False; lines = {}
    for ln in open(fn):
        t = ln.split()
        if not t: continue
        if t[0] == "RESULT" and "TIMEMAP_DONE" in ln: done = True
        if t[0] == "WID" and t[1] in ("step", "start"):
            d = {"step": int(t[3]), "t": float(t[5]), "h": float(t[7]), "line": ln.rstrip("\n")}
            for k in ("hull", "aff", "exc"):
                i = t.index(k); d[k] = [float(v) for v in t[i + 1:i + 5]]; d[k + "_s"] = t[i + 1:i + 5]
            if t[1] == "start": st = d
            else: rows.append(d)
    return st, rows, done


def lsq(xs, ys):
    n = len(xs)
    if n < 2: return float("nan")
    mx = sum(xs) / n; my = sum(ys) / n; sxx = sum((x - mx) ** 2 for x in xs)
    return sum((x - mx) * (y - my) for x, y in zip(xs, ys)) / sxx if sxx > 0 else float("nan")


def Eser(rows):
    iref = next((i for i, r in enumerate(rows) if r["t"] >= 5.0), None)
    if iref is None: return None, None, None
    ref = rows[iref]; comps = [c for c in range(4) if ref["exc"][c] > 0]
    E = [(r["t"], max(r["exc"][c] / ref["exc"][c] for c in comps)) for r in rows[iref:] if all(r["exc"][c] > 0 for c in comps)]
    return ref, comps, E


WIN = {"W": (None, 30.0), "W1": (None, 15.0), "W2": (15.0, 30.0)}


def win_pts(E, tref, key):
    lo, hi = WIN[key]; lo = tref if lo is None else lo
    return [(t, e) for t, e in E if (t >= lo if key != "W2" else t > lo) and t <= hi]


def rate(E, tref, key):
    p = win_pts(E, tref, key)
    return (lsq([t for t, _ in p], [math.log(e) for _, e in p]), len(p))


def interp_ln(rows, c, tau):
    pts = [(r["t"], r["exc"][c]) for r in rows if r["exc"][c] > 0]
    for (t1, e1), (t2, e2) in zip(pts, pts[1:]):
        if t1 <= tau <= t2:
            return math.log(e1) + (math.log(e2) - math.log(e1)) * (tau - t1) / (t2 - t1) if t2 > t1 else math.log(e1)
    return None


def main():
    a = sys.argv[1:]
    if len(a) < 6: raise SystemExit(__doc__)
    F = json.load(open(a[0])); names = ["BASE", "DET", "C0", "N1", "W3", "W4", "ZS"]
    fn = dict(zip(names, a[1:] + ["-"] * (8 - len(a))))
    R = {k: rows_of(v) for k, v in fn.items() if v != "-"}
    out = []; P = lambda s: (out.append(s), print(s))
    verdict = {}
    # ---------------- controls (each can fail)
    bst, brows, _ = R["BASE"]; dst, drows, ddone = R["DET"]
    same = [x for x in drows[:-1]]                                       # the last DET line lands on diagT by construction
    det_ok = ddone and len(same) >= 5 and dst["line"] == bst["line"] and all(x["line"] == brows[i]["line"] for i, x in enumerate(same))
    P(f"K-det: replay lines compared {len(same)} (+ start), reached diagT {ddone}: {'PASS' if det_ok else 'FAIL'}")
    starts = {}
    for k in ("C0", "N1", "W3", "W4", "ZS"):
        if k not in R: continue
        st = R[k][0]
        if k in ("C0", "N1"): ok = st is not None and st["hull_s"] == bst["hull_s"] and st["aff_s"] == bst["aff_s"] and st["exc_s"] == bst["exc_s"]
        elif k == "ZS": ok = st is not None and st["aff_s"] == bst["aff_s"]
        else: ok = st is not None
        starts[k] = ok; P(f"K-start {k}: {'PASS' if ok else 'FAIL'} (C0/N1: start hull, aff, exc equal BASE's to every printed digit; ZS: aff equal)")
    fc = F["controls"]; float_ok = bool(fc["PASS"])
    P(f"K-float: sigma0 {fc['sigma0']:.15f} ({fc['C_sig0']}), symplectic {fc['symp_rel_max']:.2e} ({fc['C_symp']}), aff at t_ref dev {['%.3e' % v for v in fc['aff_dev']]} tol {['%.3e' % v for v in fc['aff_tol']]} ({fc['C_aff']}): {'PASS' if float_ok else 'FAIL'}")
    reach = {k: (R[k][2] and any(r["t"] >= 30.0 for r in R[k][1])) for k in R if k not in ("BASE", "DET")}
    P("reached t >= 30 and diagT: " + ", ".join(f"{k} {v}" for k, v in reach.items()))
    if not det_ok:
        P("READING D1 INVALID (the determinism control failed: nothing else is read)"); return
    # ---------------- A: TRACKS / EXCEEDS (BASE against the float sigma_max from the same t_ref, at BASE's line times)
    ref, comps, E = Eser(brows); tref = ref["t"]
    fser = F["runs"][fn["BASE"]]["series"]; L = [(s["t"], s["lnsigR"]) for s in fser if s["t"] >= tref]
    rs = {}
    for key in WIN:
        lo, hi = WIN[key]; lo = tref if lo is None else lo
        p = [(t, l) for t, l in L if (t >= lo if key != "W2" else t > lo) and t <= hi]
        rs[key] = (lsq([t for t, _ in p], [l for _, l in p]), len(p))
    re = {key: rate(E, tref, key) for key in WIN}
    band = (min(v[0] for v in rs.values()), max(v[0] for v in rs.values()))
    P(f"A: t_ref {tref}; excess rate (slope of ln E) W {re['W'][0]:.4f} (n {re['W'][1]}), W1 {re['W1'][0]:.4f} (n {re['W1'][1]}), W2 {re['W2'][0]:.4f} (n {re['W2'][1]})")
    P(f"A: float ln sigma_max(Phi_t Phi_tref^-1) rate W {rs['W'][0]:.4f}, W1 {rs['W1'][0]:.4f}, W2 {rs['W2'][0]:.4f}; band [{band[0]:.4f}, {band[1]:.4f}]")
    enough = all(v[1] >= 4 for v in list(re.values()) + list(rs.values()))
    if not float_ok: A = "UNREADABLE (float control failed)"
    elif not enough: A = "UNREADABLE (fewer than 4 lines in a window)"
    else:
        tr = band[0] <= re["W"][0] <= band[1]; ex = min(re["W1"][0], re["W2"][0]) > band[1]
        A = ("UNREADABLE (both TRACKS and EXCEEDS hold)" if tr and ex else "TRACKS" if tr else "EXCEEDS" if ex else
             "UNREADABLE (" + ("below the band" if re["W"][0] < band[0] else "above the band, but a sub-window is not") + ")")
    verdict["A"] = A; P("A READING: " + A)
    # ---------------- D: the exponent p from (iii) (computed before B, which uses it)
    ws = [("BASE", F["runs"][fn["BASE"]]["w"])] + [(k, F["runs"][fn[k]]["w"]) for k in ("W3", "W4") if k in R and fn[k] in F["runs"]]
    pv = {}
    if len(ws) >= 2:
        for c in range(4):
            for tau in (5.0, 30.0):
                pts = [(math.log(w), interp_ln(R[k][1], c, tau)) for k, w in ws]
                if any(y is None for _, y in pts): continue
                full = lsq([x for x, _ in pts], [y for _, y in pts])
                pairs = [(pts[i + 1][1] - pts[i][1]) / (pts[i + 1][0] - pts[i][0]) for i in range(len(pts) - 1)]
                pv[(c, tau)] = (full, pairs)
        seed = [(math.log(w), math.log(R[k][0]["exc"][3])) for k, w in ws if R[k][0] and R[k][0]["exc"][3] > 0]
        p_seed = lsq([x for x, _ in seed], [y for _, y in seed]) if len(seed) >= 2 else float("nan")
        for (c, tau), (full, pairs) in sorted(pv.items()): P(f"D: p(component {c}, t {tau:g}) = {full:.3f}; pairwise {['%.3f' % v for v in pairs]}")
        P(f"D: p of the start excess in p_y (the lift seed, t = 0) = {p_seed:.3f} (registered prediction: 2)")
    if pv:
        allp = sorted(v[0] for v in pv.values()); n = len(allp)
        ph = allp[n // 2] if n % 2 else 0.5 * (allp[n // 2 - 1] + allp[n // 2])
        dp = max([abs(v[0] - ph) for v in pv.values()] + [abs(q - ph) for v in pv.values() for q in v[1]])
        P(f"D: p_hat (median) {ph:.3f}; delta_p (largest deviation of any component/time/pairwise estimate) {dp:.3f}")
        if dp >= 0.5: D = "UNRESOLVED (delta_p >= 0.5)"
        elif abs(ph - 1) <= dp and abs(ph - 2) > dp: D = "p ~ 1"
        elif abs(ph - 2) <= dp and abs(ph - 1) > dp: D = "p ~ 2"
        else: D = "UNRESOLVED (p_hat within delta_p of both or neither)"
    else: ph, dp, D = float("nan"), float("nan"), "NOT RUN"
    verdict["D"] = D; P("D READING: " + D)
    # ---------------- B: the full return (read only if A = TRACKS; numbers always printed)
    Lf = F["full"]["Lambda_full"]; Wend = F["full"]["aff_f_end"][0]; e0 = ref["exc"][0]
    lnS = math.log(e0) + Lf - math.log(Wend)
    P(f"B: Lambda_full {Lf:.4f}; exc_x(t_ref) {e0:.3e}; genuine x-width at T_stop (float aff_f) {Wend:.3e}; ln S = {lnS:.4f} (S = predicted x-excess at T_stop / genuine width)")
    if A != "TRACKS": B = "NOT READ (A is not TRACKS)"
    elif lnS <= 0: B = "REACHABLE at w = 1e-2 (S <= 1)"
    elif not (ph == ph): B = "NOT READ (no p)"
    else:
        phi = ph + dp; k = math.exp(lnS / (phi - 1)) if phi > 1 else float("inf")
        P(f"B: with p_hi = p_hat + delta_p = {phi:.3f}, the w shrink needed is k = S^(1/(p_hi - 1)) = {k:.3e} (D0's smallest registered w is 1e-3: k <= 10)")
        B = "SEGMENT (no w >= 1e-3 reaches T_stop with the excess under the genuine width; the fix class is segmenting)" if k > 10 else f"REACHABLE by shrinking w by {k:.3g} (>= 1e-3)"
    verdict["B"] = B; P("B READING: " + B)
    # ---------------- C: jets against C0 (read if A = EXCEEDS; numbers always printed)
    def I(k):
        if k not in R: return None
        r_, c_, E_ = Eser(R[k][1])
        if r_ is None: return None
        v = {key: rate(E_, r_["t"], key)[0] for key in WIN}; return (v["W"], min(v["W1"], v["W2"]), max(v["W1"], v["W2"]))
    ib = (re["W"][0], min(re["W1"][0], re["W2"][0]), max(re["W1"][0], re["W2"][0]))
    for k in ("C0", "N1"):
        v = I(k)
        if v: P(f"C: {k} excess rate W {v[0]:.4f}, sub-windows [{v[1]:.4f}, {v[2]:.4f}]; BASE W {ib[0]:.4f} [{ib[1]:.4f}, {ib[2]:.4f}]")
    v0 = I("C0")
    if v0 is None or not starts.get("C0") or not reach.get("C0"): C = "UNREADABLE ((i) missing, its start control failed, or it did not reach t 30)"
    elif v0[2] < ib[1]: C = "JETS DRIVE (H-b): the C0-only set's fastest sub-window is below the C^2 set's slowest"
    elif v0[1] <= ib[2] and ib[1] <= v0[2]: C = "NOT THE JETS: the sub-window ranges overlap"
    else: C = "UNREADABLE (the C0-only set grows clearly FASTER)"
    if A != "EXCEEDS": C = "NOT READ (A is not EXCEEDS); descriptive: " + C
    verdict["C"] = C; P("C READING: " + C)
    # ---------------- E: the lift seed against per-step injection, (v)
    if "ZS" in R and starts.get("ZS") and reach.get("ZS"):
        rho = max((math.exp(interp_ln(R["ZS"][1], c, 30.0) - interp_ln(brows, c, 30.0))) for c in range(4)
                  if interp_ln(R["ZS"][1], c, 30.0) is not None and interp_ln(brows, c, 30.0) is not None)
        P(f"E: rho = max_i exc_i(zero seed, t 30) / exc_i(BASE, t 30) = {rho:.4f}; seed share at t 30 = 1 - rho = {1 - rho:.4f}")
        Ev = "SEED DOMINATES (H-a): rho < 0.5" if rho < 0.5 else "PER-STEP INJECTION DOMINATES: rho >= 0.5"
    else: Ev = "NOT RUN or UNREADABLE"
    verdict["E"] = Ev; P("E READING: " + Ev)
    P("D1 READINGS " + json.dumps(verdict))


if __name__ == "__main__":
    main()
