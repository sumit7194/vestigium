"""Route-1 D5 float set-up (NOT rigorous; development only). Claude Opus 5.5 (Quantum), 2026-11-29.
The parametric centre for the beta-uniform R-symmetric half BVP at the Kerr end:
  X(beta) = (u, z_1..z_{m-1}) solves z_1 = P(w_beta + u u~), z_i = P(z_{i-1}), p_x(P(z_{m-1})) = 0,
with u~ the FIXED Kerr frame column (S2's T), as in s2_main.cpp's bvp (h = 0 at the centre).
X(0) is read from S2's certified Kerr spec (40 digits). X'(0) = (X(h) - X(-h)) / 2h by float Newton at beta = +-h,
for two h as a consistency check. The output feeds r1_dev mode bvp (the centre Xbar(bm) = X(0) + bm X'(0) and the
slope X~' are approximate by design: the parametric Krawczyk validates whatever centre it is given).
Usage: python d5_float.py <out.json>"""
import sys, json, time, numpy as np
import s1
from s1 import Pstep, fixed_point, flow

SPEC = "s2/kerr_i/bvp.spec"


def readspec(fn):
    kv = {}
    for ln in open(fn):
        p = ln.split()
        if p: kv[p[0]] = p[1:]
    return kv


def solve(beta, X0, ut, m, it=10):
    f = flow(beta); fp = fixed_point(f)[0]; X = X0.copy(); D = 2 * m - 1; hist = []
    for k in range(it):
        u, Z = X[0], X[1:].reshape(m - 1, 2); w = [fp + u * ut] + list(Z); R = np.zeros(D); J = np.zeros((D, D)); Js = []
        for i in range(m):
            o = Pstep(f, w[i]); Js.append(o[2])
            if i < m - 1: R[2 * i:2 * i + 2] = o[0] - w[i + 1]
            else: R[D - 1] = o[0][1]
        J[0:2, 0] = Js[0] @ ut
        for i in range(m - 1):
            col = 1 + 2 * i; J[2 * i:2 * i + 2, col:col + 2] = -np.eye(2)
            if 2 * i + 2 < D - 1: J[2 * i + 2:2 * i + 4, col:col + 2] = Js[i + 1]
            else: J[D - 1, col:col + 2] = Js[i + 1][1]
        nr = float(np.max(np.abs(R))); hist.append(nr)
        dX = np.linalg.solve(J, R); X = X - dX
        if np.max(np.abs(dX)) < 1e-16 * max(1.0, np.max(np.abs(X))) or (k > 2 and nr >= hist[-2]): break
    return X, fp, hist


def main():
    t0 = time.time(); S = readspec(SPEC); m = int(S["m"][0])
    T = np.array([float(v) for v in S["T"]]).reshape(2, 2); ut = T[:, 0]
    X0 = np.array([float(S["ubar"][0])] + [float(v) for v in S["z"]])
    out = dict(m=m, spec=SPEC, tstop=S["tstop"], X0=[S["ubar"][0]] + S["z"], runs=[])
    for h in (1e-6, 1e-5):
        Xp, fpp, hp = solve(h, X0, ut, m); Xm, fpm, hm = solve(-h, X0, ut, m)
        Xd = (Xp - Xm) / (2 * h)
        out["runs"].append(dict(h=h, Xprime=[repr(float(v)) for v in Xd], fpprime=[repr(float(v)) for v in (fpp - fpm) / (2 * h)],
                                hist_p=hp, hist_m=hm))
        print("h %g  u' %.6e  z1' (%.6f, %.6e)  fp' (%.6f, %.3e)  |R| %.1e %.1e  %.0f s" % (
            h, Xd[0], Xd[1], Xd[2], *((fpp - fpm) / (2 * h)), hp[-1], hm[-1], time.time() - t0), flush=True)
    a, b = (np.array([float(v) for v in r["Xprime"]]) for r in out["runs"])
    out["rel_diff_h"] = [float(abs(x - y) / max(abs(x), 1e-300)) for x, y in zip(a, b)]
    json.dump(out, open(sys.argv[1], "w"), indent=1)
    print("max rel diff between h:", max(out["rel_diff_h"]))


if __name__ == "__main__":
    main()
