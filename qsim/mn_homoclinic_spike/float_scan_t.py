"""Float scan of the slope t(beta) = v_x / v_px and its derivatives t', t'' (FLOAT ONLY; descriptive; no claims).
Registered in FLOAT_SCAN_T_PREREG.md before it ran. Claude Opus 5.5 (Quantum), 2026-11-30, at the Bridge's request.

For each beta on the lattice beta_j = j * 2.5e-3, j = -8..16 (beta in [-0.02, 0.04]), solve the R-symmetric half BVP
  X = (u, z_1..z_{m-1}),  z_1 = P(w_beta + u vu_beta),  z_i = P(z_{i-1}),  p_x(P(z_{m-1})) = 0,   m = 9,
by Newton (as s2f.sym, but continued in beta from S2's certified Kerr spec, with the beta's own fixed point and
unstable eigenvector). t = v_x / v_px with v = J_m ... J_1 vu_beta, the tangent of W^u at the symmetric point.
Noise controls at beta in {0, 0.01, 0.03}: (N1) a 10-node chain (one return closer to the fixed point);
(N2) DOP853 rtol = atol = 1e-12 instead of 1e-13. Their spread against the main value is the float noise dt.
Derived (in `read`): t/beta; t' and t'' by central differences at h in {2.5e-3, 5e-3, 1e-2} with the noise bounds
dt/h and 4 dt/h^2; least-squares polynomial fits of degree 3..6 as a cross-check.
Usage: python -I float_scan_t.py run OUT.jsonl   (resumes: betas already in OUT are skipped)
       python -I float_scan_t.py read OUT.jsonl  -> OUT.read.json and a printed table"""
import sys, os, json, time
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
import s1
from s1 import Pstep, fixed_point, flow
from d5_float import readspec, SPEC

DB = 2.5e-3; JS = list(range(0, 17)) + list(range(-1, -9, -1))       # continuation order: 0 -> 0.04, then 0 -> -0.02
CTRL = (0, 4, 12)                                                      # j of beta = 0, 0.01, 0.03
M = 9


def solve(beta, X0, m, it=14):
    f = flow(beta); fp, err, lam, vu, vs, J, T = fixed_point(f)
    X = X0.copy(); D = 2 * m - 1; hist = []
    for k in range(it):
        u, Z = X[0], X[1:].reshape(m - 1, 2); w = [fp + u * vu] + list(Z); R = np.zeros(D); Jm = np.zeros((D, D)); Js = []
        for i in range(m):
            o = Pstep(f, w[i])
            if o is None: return None
            Js.append(o[2])
            if i < m - 1: R[2 * i:2 * i + 2] = o[0] - w[i + 1]
            else: R[D - 1] = o[0][1]
        nr = float(np.max(np.abs(R))); hist.append(nr)
        Jm[0:2, 0] = Js[0] @ vu
        for i in range(m - 1):
            col = 1 + 2 * i; Jm[2 * i:2 * i + 2, col:col + 2] = -np.eye(2)
            if 2 * i + 2 < D - 1: Jm[2 * i + 2:2 * i + 4, col:col + 2] = Js[i + 1]
            else: Jm[D - 1, col:col + 2] = Js[i + 1][1]
        if nr < 1e-15 or (k > 3 and nr >= min(hist[:-1])) or k == it - 1: break   # v below uses this X's Js
        X = X - np.linalg.solve(Jm, R)
    v = vu.copy()
    for Jk in Js: v = Jk @ v                                            # tangent at the last solved X (Js of the final residual)
    return dict(X=[repr(float(x)) for x in X], fp=[float(x) for x in fp], lam=lam, vu=[float(x) for x in vu],
                v=[repr(float(x)) for x in v], t=float(v[0] / v[1]), hist=hist, res=hist[-1])


def prepend(X, lam):                                                    # the same orbit with one more node: u/lam first
    return np.concatenate([[X[0] / lam], np.zeros(2), X[1:]])


def run(out):
    S = readspec(SPEC); X0 = np.array([float(S["ubar"][0])] + [float(v) for v in S["z"]])
    done = {}
    if os.path.exists(out):
        for ln in open(out):
            r = json.loads(ln); done[(r["j"], r["kind"])] = r
    t0 = time.time(); prev = {}
    for j in JS:
        beta = j * DB; start = X0 if j == 0 else prev[j - 1 if j > 0 else j + 1]
        if (j, "main") in done: prev[j] = np.array([float(x) for x in done[(j, "main")]["X"]]); continue
        r = solve(beta, start, M); rec = dict(j=j, beta=beta, kind="main", m=M, sec=time.time() - t0)
        rec.update(r if r else dict(failed=True)); open(out, "a").write(json.dumps(rec) + "\n")
        print("j %3d beta %+.4f t %s res %s  %.0f s" % (j, beta, rec.get("t"), rec.get("res"), rec["sec"]), flush=True)
        if r is None: break
        prev[j] = np.array([float(x) for x in r["X"]])
    for j in CTRL:
        if j not in prev: continue
        beta = j * DB; main = [json.loads(l) for l in open(out) if json.loads(l)["j"] == j and json.loads(l)["kind"] == "main"][0]
        Xm = prev[j]
        if (j, "N1") not in done:
            f = flow(beta); fp, err, lam, vu, vs, J, T = fixed_point(f)
            Xs = prepend(Xm, lam); Xs[1:3] = Pstep(f, fp + Xs[0] * vu)[0]
            r = solve(beta, Xs, M + 1); rec = dict(j=j, beta=beta, kind="N1", m=M + 1, sec=time.time() - t0)
            rec.update(r if r else dict(failed=True)); open(out, "a").write(json.dumps(rec) + "\n")
            print("N1 beta %+.4f t %s (main %s)  %.0f s" % (beta, rec.get("t"), main["t"], rec["sec"]), flush=True)
        if (j, "N2") not in done:
            s1.RT["rtol"] = s1.RT["atol"] = 1e-12
            r = solve(beta, Xm, M); s1.RT["rtol"] = s1.RT["atol"] = 1e-13
            rec = dict(j=j, beta=beta, kind="N2", m=M, rtol=1e-12, sec=time.time() - t0)
            rec.update(r if r else dict(failed=True)); open(out, "a").write(json.dumps(rec) + "\n")
            print("N2 beta %+.4f t %s (main %s)  %.0f s" % (beta, rec.get("t"), main["t"], rec["sec"]), flush=True)
    print("float_scan_t run done, %.0f s" % (time.time() - t0), flush=True)


def read(out):
    R = [json.loads(l) for l in open(out)]
    main = {r["j"]: r for r in R if r["kind"] == "main" and not r.get("failed")}
    ctl = [r for r in R if r["kind"] != "main" and not r.get("failed")]
    dts = [abs(r["t"] - main[r["j"]]["t"]) for r in ctl if r["j"] in main]
    dt = max(dts + [abs(main[0]["t"])]) if 0 in main else max(dts)     # t(0) = 0 exactly, so |t(0)| is noise too
    o = dict(noise_dt=dt, noise_parts=dict(ctl=[(r["j"], r["kind"], r["t"] - main[r["j"]]["t"]) for r in ctl if r["j"] in main],
                                         t0=main.get(0, {}).get("t")), rows=[])
    print("noise dt = %.3e (max of the control spreads and |t(0)|)" % dt)
    print("%8s %14s %12s | %s | %s" % ("beta", "t", "t/beta", "t' at h=2.5e-3, 5e-3, 1e-2 (+- dt/h)", "t'' at h (+- 4dt/h^2)"))
    for j in sorted(main):
        b = main[j]["beta"]; t = main[j]["t"]; row = dict(j=j, beta=b, t=t, t_over_beta=(t / b if j else None), d1={}, d2={})
        for k, h in ((1, DB), (2, 2 * DB), (4, 4 * DB)):
            if j - k in main and j + k in main:
                tp, tm = main[j + k]["t"], main[j - k]["t"]
                row["d1"][repr(h)] = [(tp - tm) / (2 * h), dt / h]; row["d2"][repr(h)] = [(tp + tm - 2 * t) / h ** 2, 4 * dt / h ** 2]
        o["rows"].append(row)
        f1 = " ".join("%+.5e(%.0e)" % tuple(v) for v in row["d1"].values()); f2 = " ".join("%+.3e(%.0e)" % tuple(v) for v in row["d2"].values())
        print("%+8.4f %+14.6e %12s | %s | %s" % (b, t, ("%+.6e" % row["t_over_beta"]) if j else "-", f1, f2))
    bs = np.array([main[j]["beta"] for j in sorted(main)]); ts = np.array([main[j]["t"] for j in sorted(main)])
    o["fits"] = []
    for deg in (3, 4, 5, 6):
        for zero in (False, True):
            A = np.vander(bs, deg + 1, increasing=True)
            if zero: A = A[:, 1:]
            c, *_ = np.linalg.lstsq(A, ts, rcond=None)
            if zero: c = np.concatenate([[0.0], c])
            P = np.polynomial.Polynomial(c); res = float(np.max(np.abs(P(bs) - ts)))
            fit = dict(deg=deg, t0_forced=zero, coef=[float(x) for x in c], maxres=res,
                       t1_at_0=float(P.deriv(1)(0)), t2_at=[[float(x), float(P.deriv(2)(x))] for x in (0, 0.01, 0.02, 0.03)],
                       t1_range_0_003=[float(np.min(P.deriv(1)(np.linspace(0, .03, 301)))), float(np.max(P.deriv(1)(np.linspace(0, .03, 301))))])
            o["fits"].append(fit)
            print("fit deg %d%s: maxres %.1e  t'(0) %+.6e  t'' at 0/.01/.02/.03: %s  t' range on [0,.03] [%+.5e, %+.5e]" % (
                deg, " t(0)=0" if zero else "", res, fit["t1_at_0"], " ".join("%+.3e" % v for _, v in fit["t2_at"]), *fit["t1_range_0_003"]))
    json.dump(o, open(out.replace(".jsonl", "") + ".read.json", "w"), indent=1)


if __name__ == "__main__":
    {"run": run, "read": read}[sys.argv[1]](sys.argv[2])
