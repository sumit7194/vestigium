"""Route 3 D0: float probe for the legs question (DIAGNOSTIC ONLY; not rigorous; not a Stage A step).
Claude Opus 5.5 (Quantum), 2026-12-01. The reading rule is fixed in ROUTE3_D0_RESULT.md ("Probe") BEFORE this runs.

For a return map (node k -> its next y = 0 crossing) and the D0 set S(w) = {centre curve over beta in [0, w]} with its
x/p_x thickness r3, the probe integrates (float, DOP853, rtol = atol = 1e-13):
  - the centre orbit at beta_bar = w/2 with its 4x4 variational matrix;
  - beta_bar +- h (h = 1e-6 and 1e-7) for the curve-tangent column (start point AND field move with beta);
  - beta_bar +- w/2 (the set's extremes) for the nonlinear defect (descriptive).
The set's linear image at fixed t has columns c1 = Phi_t DL e_x r3x, c2 = Phi_t DL e_px r3p, c3 = (dz/dbeta)_t * w/2.
Each column splits into a time shift tau_j f (tau_j chosen so the rest is orthogonal to the configuration velocity) and
a transverse rest. Position hulls (max of the x and y sums of |.|) give A(t) (along-flow) and Tr(t) (transverse).
W_end = the x-hull (Kepler: the y-hull) of the section-projected end image Pr M(T_ret).
Usage: python -I d0_probe.py <out.json>"""
import sys, os, json, time, math
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
from scipy.integrate import solve_ivp
import s1
from d0_prep import series
from d5_float import readspec, SPEC

RT = dict(rtol=1e-13, atol=1e-13)
R_HELP, FLOOR, U_END = 10.0, 1e-2, 0.1                     # fixed in ROUTE3_D0_RESULT.md before any run
_FL = {}


def mnflow(beta):
    k = repr(float(beta))
    if k not in _FL: _FL[k] = s1.flow(float(beta))
    return _FL[k]


def tstop(k):                                              # node k's float return time - 2, as d0_prep.tstop8 (k = 8)
    return float(readspec(os.path.join(HERE, SPEC))["tstop"][k]) - 2.0


class MN:
    def __init__(self, k):
        self.k = k; self.ch, _ = series(); self.T = tstop(k) + 2.0; self.sec = 1; self.out = 0
    def start(self, beta, dx=0.0, dp=0.0):
        f = mnflow(beta); x = float(self.ch[2 * self.k - 1](beta)) + dx; px = float(self.ch[2 * self.k](beta)) + dp
        py = f.py_of(x, px)
        if not np.isfinite(py): raise SystemExit("lift failed")
        return f, np.array([x, 0.0, px, py])
    def DL(self, beta):                                    # d(state)/d(x, px) of the lift at the centre, py from H = -1/2
        f, z = self.start(beta); e = 1e-7
        dpx_ = (self.start(beta, dx=e)[1][3] - self.start(beta, dx=-e)[1][3]) / (2 * e)
        dpp_ = (self.start(beta, dp=e)[1][3] - self.start(beta, dp=-e)[1][3]) / (2 * e)
        return np.array([1, 0, 0, dpx_]), np.array([0, 0, 1, dpp_])
    def run(self, beta, var=False, dx=0.0, dp=0.0):
        f, z = self.start(beta, dx, dp); s0 = np.concatenate([z, np.eye(4).ravel()]) if var else z
        ev = lambda t, s: s[1]; ev.direction = 1.0
        sol = solve_ivp(f.rhs, (0.0, self.T + 3.0), s0, method="DOP853", dense_output=True, events=ev, **RT)
        tr = [t for t in sol.t_events[0] if t > 10.0]
        if not tr: raise SystemExit("no return")
        return sol.sol, float(tr[0]), (lambda s: np.array(f._f(*s[:4]), float))


class Kep:                                                 # control K1's problem: mu = 1 + beta, (1, 0) with (0, 1.2), to x = 0 (x decreasing)
    def __init__(self): self.T = 3.0; self.sec = 0; self.out = 1; self.k = "kepler"
    @staticmethod
    def field(mu):
        def f(s):
            x, y, vx, vy = s[:4]; r3 = (x * x + y * y) ** 1.5; return np.array([vx, vy, -mu * x / r3, -mu * y / r3])
        def J(s):
            x, y = s[0], s[1]; r2 = x * x + y * y; r5 = r2 ** 2.5
            a = mu * (3 * x * x - r2) / r5; b = mu * 3 * x * y / r5; c = mu * (3 * y * y - r2) / r5
            return np.array([[0, 0, 1, 0], [0, 0, 0, 1], [a, b, 0, 0], [b, c, 0, 0]])
        return f, J
    def DL(self, beta): return np.array([1.0, 0, 0, 0]), np.array([0, 0, 0, 1.0])
    def run(self, beta, var=False, dx=0.0, dp=0.0):
        f, J = self.field(1.0 + beta); z = np.array([1.0 + dx, 0.0, 0.0, 1.2 + dp])
        rhs = (lambda t, s: np.concatenate([f(s), (J(s) @ s[4:].reshape(4, 4)).ravel()])) if var else (lambda t, s: f(s))
        s0 = np.concatenate([z, np.eye(4).ravel()]) if var else z
        ev = lambda t, s: s[0]; ev.direction = -1.0
        sol = solve_ivp(rhs, (0.0, self.T), s0, method="DOP853", dense_output=True, events=ev, **RT)
        tr = [t for t in sol.t_events[0] if t > 0.05]
        if not tr: raise SystemExit("no crossing")
        return sol.sol, float(tr[0]), f


def probe(P, w, r3x, r3p, checks=False):
    t0 = time.time(); bb = w / 2.0; dl = w / 2.0
    sc, Tc, fc = P.run(bb, var=True); grid = np.linspace(0.0, Tc, 4001)
    tan = {}
    for h in ((1e-6, 1e-7) if checks else (1e-6,)):
        sp_, Tp, _ = P.run(bb + h); sm_, Tm, _ = P.run(bb - h)
        tan[h] = (sp_, sm_, (Tp - Tm) / (2 * h))
    sp_, sm_, dTdb = tan[1e-6]
    ex = [P.run(bb + dl), P.run(bb - dl)]
    ux, up = P.DL(bb)
    A = np.zeros(grid.size); Tr = np.zeros(grid.size); N = np.zeros(grid.size); taus = np.zeros(grid.size); gmin = np.inf
    for i, t in enumerate(grid):
        s = sc(t); z = s[:4]; Phi = s[4:].reshape(4, 4); fv = fc(z)
        cols = [Phi @ ux * r3x, Phi @ up * r3p, (sp_(t)[:4] - sm_(t)[:4]) / 2e-6 * dl]
        nrm = np.array([fv[0], fv[1], 0.0, 0.0]); den = nrm @ fv
        al = []; trv = []
        for c in cols:
            tau = (nrm @ c) / den; al.append(tau * fv); trv.append(c - tau * fv)
        taus[i] = sum(abs((nrm @ c) / den) for c in cols)
        A[i] = max(sum(abs(a[0]) for a in al), sum(abs(a[1]) for a in al))
        Tr[i] = max(sum(abs(v[0]) for v in trv), sum(abs(v[1]) for v in trv))
        N[i] = max(np.max(np.abs(ex[0][0](t)[:2] - z[:2] - cols[2][:2])), np.max(np.abs(ex[1][0](t)[:2] - z[:2] + cols[2][:2])))
        if P.k != "kepler": gmin = min(gmin, z[0] ** 2 - 1 + z[1] ** 2)
    # the end: section-projected linear image and the extremes' true section points
    s = sc(Tc); z = s[:4]; Phi = s[4:].reshape(4, 4); fv = fc(z); e = np.eye(4)[P.sec]
    Pr = np.eye(4) - np.outer(fv, e) / fv[P.sec]
    tc = (sp_(Tc)[:4] - sm_(Tc)[:4]) / 2e-6 * dl
    cend = [Pr @ (Phi @ ux * r3x), Pr @ (Phi @ up * r3p), Pr @ tc]
    o = P.out; W_end = sum(abs(c[o]) for c in cend)
    pend = [r[0](r[1])[:4] for r in ex]; N_end = max(abs(pend[0][o] - z[o] - cend[2][o]), abs(pend[1][o] - z[o] + cend[2][o]))
    iA, iT = int(np.argmax(A)), int(np.argmax(Tr))
    res = dict(node=P.k, w=w, r3=[r3x, r3p], T_ret=Tc, dT_dbeta=dTdb, T_ret_extremes=[ex[0][1], ex[1][1]],
               A_max=float(A[iA]), t_A_max=float(grid[iA]), Tr_max=float(Tr[iT]), t_Tr_max=float(grid[iT]),
               A_at_Tstop=float(np.interp(Tc - 2.0, grid, A)) if P.k != "kepler" else None,
               tau_sum_max=float(np.max(taus)), W_end=float(W_end), N_max=float(np.max(N)), t_N_max=float(grid[int(np.argmax(N))]),
               N_end=float(N_end), g_min_centre=(float(gmin) if np.isfinite(gmin) else None), secs=time.time() - t0)
    res["F"] = res["A_max"] / res["W_end"]; res["Q"] = res["Tr_max"] / res["W_end"]
    U = res["W_end"] >= U_END
    L = (not U) and ((res["A_max"] >= FLOOR and res["F"] >= R_HELP) or (res["Tr_max"] >= FLOOR and res["Q"] >= R_HELP))
    res["reading"] = "U" if U else ("L" if L else "N")
    if checks:                                             # consistency control C1 (must agree to 1e-3 relative)
        sq, sr, _ = tan[1e-7]; d1 = 0.0; d2 = 0.0; mag1 = 0.0; mag2 = 0.0
        hx = 1e-7; xp_ = P.run(bb, dx=hx)[0]; xm_ = P.run(bb, dx=-hx)[0]
        for t in grid[::20]:
            a = (sp_(t)[:4] - sm_(t)[:4]) / 2e-6; b = (sq(t)[:4] - sr(t)[:4]) / 2e-7
            d1 = max(d1, np.max(np.abs(a - b))); mag1 = max(mag1, np.max(np.abs(a)))
            s_ = sc(t); v = s_[4:].reshape(4, 4) @ ux; fd = (xp_(t)[:4] - xm_(t)[:4]) / (2 * hx)
            d2 = max(d2, np.max(np.abs(v - fd))); mag2 = max(mag2, np.max(np.abs(v)))
        res["C1_tangent_rel"] = d1 / mag1; res["C1_var_rel"] = d2 / mag2
        res["C1_PASS"] = bool(res["C1_tangent_rel"] <= 1e-3 and res["C1_var_rel"] <= 1e-3)
    print(json.dumps({k: v for k, v in res.items()}), flush=True)
    return res


def thick(k, w):                                           # node k's curve thickness over [0, w]: |c2| d^2 + |c3| d^3 (+ ball), d = w/2
    ch, _ = series(); bb = w / 2; d = w / 2
    r = []
    for c in (ch[2 * k - 1], ch[2 * k]):
        c2 = c.deriv(2)(bb) / 2; c3 = c.deriv(3)(bb) / 6; r.append(abs(c2) * d * d + abs(c3) * d ** 3 + 2.3e-10)
    return r


if __name__ == "__main__":
    out = sys.argv[1]; R = {}
    ball = 2.3e-10
    R["target_node8_w1e-2"] = probe(MN(8), 1e-2, 1.5862e-5, 5.7938e-6, checks=True)   # A-1's r3 (d0_stageA1.out line 2)
    R["control_kepler_w1e-2"] = probe(Kep(), 1e-2, ball, ball)                           # K1: CAPD sets survived to order 4
    R["control_node8_w1e-8"] = probe(MN(8), 1e-8, ball, ball)                            # D5d: node 8's C2 set survived
    R["descriptive_node1_w1e-2"] = probe(MN(1), 1e-2, *thick(1, 1e-2))                  # no CAPD evidence at this w
    t = R["target_node8_w1e-2"]
    if not t["C1_PASS"]: R["READING"] = "INVALID (consistency control C1 failed)"
    elif R["control_kepler_w1e-2"]["reading"] != "N" or R["control_node8_w1e-8"]["reading"] != "N":
        R["READING"] = "NOT DECIDED (a discrimination control read U or L)"
    else: R["READING"] = {"U": "legs UNLIKELY to help", "L": "legs LIKELY to help", "N": "NO SIGNATURE (legs not indicated)"}[t["reading"]]
    json.dump(R, open(out, "w"), indent=1); print("READING", R["READING"])
