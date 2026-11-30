"""The beta-jet check of X (FLOAT ONLY; descriptive; no claims). Registered in JET_CHECK_X_PREREG.md before it ran.
Claude Opus 5.5 (Quantum), 2026-11-30, on the Bridge's ruling (Option 0 + the jet check).

X(beta) = the R-symmetric half-BVP solution (u, z_1..z_8), m = 9, as float_scan_t.solve (beta's own fixed point and
unstable eigenvector). Its beta-dependence is read by Chebyshev interpolation of float solves at the N = 24
first-kind Chebyshev points of [-a, a], for a = 0.04 and a = 0.02 (X is float-accurate to ~1e-13 at the nodes,
measured from the t-scan's controls). From the coefficient decay: the Bernstein-ellipse parameter rho and the bracket
[B, A] = a (rho -+ 1/rho) / 2 for the distance from 0 to the nearest singularity; the low Taylor coefficients c_0..c_4
(significant part of the series only) at beta0 = 0, 0.03; the conservative distance R_s from beta0 to the ellipse; the
envelope M = max_{k=2..4} |c_k| R_s^k; the least degree q with M x^{q+1} / (1 - x) < 1e-10, x = (w/2) / R_s (the BVP
node ball, D5d), for w in the route-3 ladder; and the route-3 (3b) core-h projection under
ROUTES_COMPARISON_2026-11-30.md's cost model (both signs).
Usage: python -I jet_check_x.py run OUT.jsonl  |  python -I jet_check_x.py read OUT.jsonl"""
import sys, os, json, time, math
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
from float_scan_t import solve, M
from d5_float import readspec, SPEC

AS = (0.04, 0.02); N = 24; RBAR = 1e-10; WS = (1e-4, 1e-3, 1e-2, 3e-2)


def nodes(a): return [a * math.cos(math.pi * (k + 0.5) / N) for k in range(N)]


def ka(out):
    """control c-KA (known answer): a synthetic X with a simple pole at beta = 0.1 and 1e-13 noise, through the SAME
    read. PASS iff both radius brackets contain 0.1 and R_s(0.03) is within 2% of the true 0.07."""
    rng = np.random.default_rng(1); open(out, "w").close()
    for a in AS:
        for k, b in enumerate(nodes(a)):
            X = [1e-12] + [(-0.0073 / (1 - b / 0.1) + 0.0073 * (1 + b / 0.1)) * (1 + 0.1 * i) + 2.75 + rng.normal() * 1e-13 for i in range(16)]
            open(out, "a").write(json.dumps(dict(a=a, k=k, beta=b, X=[repr(x) for x in X], res=0.0, t=0.0)) + "\n")
    read(out); o = json.load(open(out.replace(".jsonl", "") + ".read.json"))
    br = [o["per_a"][repr(a)]["fit"] for a in AS]
    ok = all(f and f["B"] and f["B"] <= 0.1 <= f["A"] * (1 + 1e-9) for f in br) and abs(o["q_of_w"]["0.03"]["Rs"] - 0.07) <= 0.02 * 0.07
    print("c-KA known-answer control:", "PASS" if ok else "FAIL", flush=True)
    return ok


def run(out):
    S = readspec(SPEC); X0 = np.array([float(S["ubar"][0])] + [float(v) for v in S["z"]])
    sols = {0.0: X0}                                                   # continuation starts (beta -> X)
    scan = os.path.join(HERE, "capd", "dev_out", "float_scan_t.jsonl")
    for ln in open(scan):
        r = json.loads(ln)
        if r["kind"] == "main" and not r.get("failed"): sols[r["beta"]] = np.array([float(x) for x in r["X"]])
    done = set()
    if os.path.exists(out):
        for ln in open(out):
            r = json.loads(ln); done.add((r["a"], r["k"])); sols[r["beta"]] = np.array([float(x) for x in r["X"]])
    ka(out.replace(".jsonl", "") + "_ka.jsonl")
    t0 = time.time()
    for a in AS:
        bs = nodes(a); order = sorted(range(N), key=lambda k: abs(bs[k]))
        for k in order:
            if (a, k) in done: continue
            b = bs[k]; near = min(sols, key=lambda x: abs(x - b)); r = solve(b, sols[near], M)
            rec = dict(a=a, k=k, beta=b, start=near, sec=time.time() - t0)
            if r is None:
                rec["failed"] = True; open(out, "a").write(json.dumps(rec) + "\n"); print("FAILED a %g k %d beta %+.6f" % (a, k, b), flush=True); continue
            rec.update(X=r["X"], res=r["res"], t=r["t"]); open(out, "a").write(json.dumps(rec) + "\n")
            sols[b] = np.array([float(x) for x in r["X"]])
            print("a %.2f k %2d beta %+.6f res %.1e t %+.6e  %.0f s" % (a, k, b, r["res"], r["t"], rec["sec"]), flush=True)
    print("jet_check_x run done, %.0f s" % (time.time() - t0), flush=True)


def proj(q, w):                                                       # (3b), dev settings, both signs: core-h
    return (0.06 / w) * 9 * (28 / 60) * math.comb(q + 7, 5) / 21


def ell_dist(a, rho, b0, n=20000):                                   # distance from b0 (real) to the Bernstein ellipse E_rho of [-a, a]
    th = np.linspace(0, 2 * np.pi, n); z = a * (rho * np.exp(1j * th) + np.exp(-1j * th) / rho) / 2
    return float(np.min(np.abs(z - b0)))


def read(out):
    R = [json.loads(l) for l in open(out) if not json.loads(l).get("failed")]
    o = dict(per_a={}, taylor_low={}, q_of_w={}, projection={})
    X2ref = -1.461 / 2                                                 # d5d_x2_float.out: z1x'' ~ -1.461 (h = 1e-5)
    trunc_series = {}
    for a in AS:
        rows = sorted([r for r in R if r["a"] == a], key=lambda r: r["beta"])
        if len(rows) < N:
            o["per_a"][repr(a)] = dict(incomplete=len(rows)); print("a %g: only %d of %d solves; no fit" % (a, len(rows), N)); continue
        b = np.array([r["beta"] for r in rows]); Y = np.array([[float(x) for x in r["X"]] for r in rows])
        ch = [np.polynomial.Chebyshev.fit(b, Y[:, i], N - 1, domain=[-a, a]) for i in range(Y.shape[1])]
        Cz = np.max(np.abs(np.array([c.coef for c in ch[1:]])), axis=0); Cu = np.abs(ch[0].coef)
        plateau = float(np.median(Cz[-6:])); use = [k for k in range(2, N) if Cz[k] > 100 * plateau]
        fit = None
        if len(use) >= 3:
            sl, ic = np.polyfit(use, np.log(Cz[use]), 1); rho = float(math.exp(-sl))
            fit = dict(k_used=use, rho=rho, B=(a * (rho - 1 / rho) / 2 if rho > 1 else None), A=a * (rho + 1 / rho) / 2)
        kmax = (max(use) + 1) if use else 3
        trunc_series[a] = [np.polynomial.Chebyshev(c.coef[:kmax], domain=[-a, a]) for c in ch]   # significant part only
        o["per_a"][repr(a)] = dict(Cz=[float(x) for x in Cz], Cu=[float(x) for x in Cu], plateau=plateau, fit=fit, kept=kmax)
        print("a %.2f: max_z |cheb_k| " % a + " ".join("%.1e" % x for x in Cz))
        print("        plateau %.1e; geometric fit on k=%s: %s" % (plateau, use, fit))
    fa = o["per_a"].get(repr(AS[0]), {}).get("fit"); fb = o["per_a"].get(repr(AS[1]), {}).get("fit")
    ok = bool(fa and fb and fa["B"] and fb["B"])
    o["radius_consistent"] = bool(max(fa["B"], fb["B"]) <= min(fa["A"], fb["A"])) if ok else None
    print("radius brackets [B, A]: a=0.04 %s, a=0.02 %s; overlap: %s" % (
        fa and (fa["B"], fa["A"]), fb and (fb["B"], fb["A"]), o["radius_consistent"]))
    if AS[0] in trunc_series:
        S_ = trunc_series[AS[0]]
        c2z1x = float(S_[1].deriv(2)(0.0) / 2)
        o["cross_check"] = dict(c2_z1x=c2z1x, ref=X2ref, rel_diff=abs(c2z1x - X2ref) / abs(X2ref), agree_3pct=bool(abs(c2z1x - X2ref) <= 0.03 * abs(X2ref)))
        print("cross-check z1x''/2 at 0: %+.4f vs d5_x2 %+.4f (rel %.2e; within 3%%: %s)" % (c2z1x, X2ref, o["cross_check"]["rel_diff"], o["cross_check"]["agree_3pct"]))
        for b0 in (0.0, 0.03):
            ck = [max(abs(c.deriv(k)(b0) / math.factorial(k)) if k else abs(c(b0)) for c in S_[1:]) for k in range(5)]
            o["taylor_low"][repr(b0)] = ck; print("Taylor max_z |c_k|, k = 0..4, at beta0 = %.2f: " % b0 + " ".join("%.3e" % x for x in ck))
    if ok and AS[0] in trunc_series:
        rho = fa["rho"]
        for b0 in (0.0, 0.03):
            Rs = ell_dist(AS[0], rho, b0)                              # conservative distance to a singularity on E_rho
            Mb = max(o["taylor_low"][repr(b0)][k] * Rs ** k for k in (2, 3, 4))   # envelope |c_k| <= M R^-k over k = 2..4
            def tr(q, w):
                x = (w / 2) / Rs
                return Mb * x ** (q + 1) / (1 - x) if x < 1 else float("inf")
            o["q_of_w"][repr(b0)] = dict(Rs=Rs, M=Mb, q={repr(w): next((q for q in range(1, 40) if tr(q, w) < RBAR), None) for w in WS})
            print("beta0 %.2f: R_s %.4f, M %.3e, least q for truncation < %.0e: %s" % (b0, Rs, Mb, RBAR, o["q_of_w"][repr(b0)]["q"]))
        for w in WS:
            qs = [o["q_of_w"][repr(b0)]["q"][repr(w)] for b0 in (0.0, 0.03)]
            q = None if None in qs else max(qs); chh = proj(q, w) if q is not None else None
            o["projection"][repr(w)] = dict(q=q, core_h=chh, reading=(None if chh is None else "TAMED" if chh <= 120 else "PARTIAL" if chh <= 1200 else "BLOCKED"))
            print("w %.0e: q %s, (3b) projection %s core-h -> %s" % (w, q, None if chh is None else "%.0f" % chh, o["projection"][repr(w)]["reading"]))
        best = min((dict(w=float(k), **v) for k, v in o["projection"].items() if v["core_h"] is not None), key=lambda v: v["core_h"], default=None)
        o["best"] = best; print("best over the ladder:", best)
    json.dump(o, open(out.replace(".jsonl", "") + ".read.json", "w"), indent=1)


if __name__ == "__main__":
    {"run": run, "read": read, "ka": ka}[sys.argv[1]](sys.argv[2])
