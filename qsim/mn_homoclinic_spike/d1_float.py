"""Route 3 D1 (ROUTE3_D0_PREREG.md, amendment D1), pass (iv): the FLOAT stretching along the D0 reference orbit.
DIAGNOSTIC ONLY (float, not rigorous). Claude Opus 5.5 (Quantum), 2026-12-02. Rules fixed in the amendment BEFORE any run.

Reference orbit: node 8's centre at beta_bar of the BASE spec (1/200), lifted (p_y from H = -1/2), DOP853 rtol = atol =
1e-13, with the 4x4 variational matrix Phi_t (state w.r.t. initial state, beta fixed). The curve tangent (dz/dbeta)_t is a
central difference h = 1e-6 in which the start point and the field both move with beta (as d0_probe.py).
For every diag output given, at each of its WID step times t (and its t_ref = first WID step with t >= 5):
  lnsig0(t)  = ln sigma_max(Phi_t)                      (from t = 0)
  lnsigR(t)  = ln sigma_max(Phi_t Phi_tref^-1)          (from that run's t_ref)
  aff_f(t)   = 2 (|Phi DL e_x| r3x + |Phi DL e_px| r3p + |dz/dbeta| w/2), per component (that run's w and r3; the float
               twin of d0_main's aff = sum_j |mid(D) B5|_ij 2 r0_j)
  bcol(t)    = |dz/dbeta|_t * w, per component
  U(t)       = d0_main aff's own uncertainty from the set Jacobian's width: (wJ1/2) sum_j 2 r0_j sum_k |B5_kj| (needs J1)
Full return (to the spec's T_stop): lnsig0 and lnsigR(base t_ref) on a 0.25 grid and at T_stop; aff_f at T_stop (base w, r3).
Controls: C-sig0 |sigma_max(Phi_0) - 1| <= 1e-12; C-symp max_t ||Phi^T J Phi - J||_max / sigma_max(t)^2 <= 1e-6 over the
whole return; C-aff at the base t_ref: |aff_f,i - aff_i| <= U_i + 1e-3 aff_f,i for every component i.
Usage: python -I d1_float.py OUT.json BASE_DIAG_OUT [OTHER_DIAG_OUT ...]"""
import sys, os, json, time
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
from scipy.integrate import solve_ivp
from fractions import Fraction
import d0_probe as DP

RT = dict(rtol=1e-13, atol=1e-13)
JS = np.array([[0, 0, 1, 0], [0, 0, 0, 1], [-1, 0, 0, 0], [0, -1, 0, 0]], float)


def readout(fn):
    spec = None; r3 = None; rows = []; start = None
    for ln in open(fn):
        t = ln.split()
        if not t: continue
        if t[0] == "RUN": spec = t[t.index("spec") + 1]
        elif t[0] == "COVERAGE" and t[1] == "OK": r3 = [float(v) for v in t[t.index("r3") + 1:t.index("r3") + 4]]
        elif t[0] == "WID" and t[1] in ("step", "start"):
            d = {"step": int(t[3]), "t": float(t[5]), "h": float(t[7])}
            for key in ("hull", "aff", "exc"):
                i = t.index(key); d[key] = [float(v) for v in t[i + 1:i + 5]]
            d["J1w"] = float(t[t.index("J1") + 2]) if "J1" in t else None
            if t[1] == "start": start = d
            else: rows.append(d)
    if spec is None or r3 is None: raise SystemExit("no RUN/COVERAGE line in " + fn)
    sp = {}
    for ln in open(os.path.join(HERE, "capd", spec)):
        p = ln.split()
        if p and p[0][0] != "#": sp[p[0]] = p[1:]
    return dict(file=fn, spec=spec, w=float(Fraction(sp["w"][0])), bbar=float(Fraction(sp["bbar"][0])), Tstop=float(sp["Tstop"][0]),
                ca1=float(sp["ca"][1]), cb1=float(sp["cb"][1]), r3=r3, rows=rows, start=start)


def main():
    out, files = sys.argv[1], sys.argv[2:]; t0 = time.time()
    runs = [readout(f) for f in files]; base = runs[0]; bb = base["bbar"]; T = base["Tstop"]
    for r in runs:
        if abs(r["bbar"] - bb) > 0 or abs(r["Tstop"] - T) > 0: raise SystemExit("D1 runs must share beta_bar and T_stop: " + r["file"])
    P = DP.MN(8); f, z = P.start(bb)
    sol = solve_ivp(f.rhs, (0.0, T), np.concatenate([z, np.eye(4).ravel()]), method="DOP853", dense_output=True, **RT).sol
    sp_ = P.run(bb + 1e-6)[0]; sm_ = P.run(bb - 1e-6)[0]
    ux, up = P.DL(bb)
    tan = lambda t: (sp_(t)[:4] - sm_(t)[:4]) / 2e-6
    Phi = lambda t: sol(t)[4:].reshape(4, 4)
    sig = lambda M: float(np.linalg.svd(M, compute_uv=False)[0])
    # B5 in float: columns (DL e_x, DL e_px, tangent at 0), each with its beta-row (0, 0, 1)
    B5 = [np.append(ux, 0.0), np.append(up, 0.0), np.append(tan(0.0), 1.0)]
    res = dict(beta_bar=bb, Tstop=T, runs={})
    for r in runs:
        rows = r["rows"]; iref = next((i for i, x in enumerate(rows) if x["t"] >= 5.0), None)
        if iref is None: res["runs"][r["file"]] = dict(error="no WID step with t >= 5"); continue
        tref = rows[iref]["t"]; Pinv = np.linalg.inv(Phi(tref)); r0 = [r["r3"][0], r["r3"][1], r["w"] / 2 * 1.000001]
        ser = []
        for x in rows:
            t = x["t"]
            if t > T: break
            M = Phi(t); cols = [M @ ux * r0[0], M @ up * r0[1], tan(t) * r0[2]]
            aff = 2 * sum(np.abs(c) for c in cols)
            U = None
            if x["J1w"] is not None:
                U = x["J1w"] / 2 * sum(2 * r0[j] * float(np.sum(np.abs(B5[j]))) for j in range(3))
            ser.append(dict(step=x["step"], t=t, lnsig0=float(np.log(sig(M))), lnsigR=float(np.log(sig(M @ Pinv))),
                            aff_f=[float(v) for v in aff], bcol=[float(v) for v in np.abs(tan(t)) * r["w"]], U=U))
        res["runs"][r["file"]] = dict(spec=r["spec"], w=r["w"], r3=r["r3"], tref=tref, series=ser)
    # full return, from the BASE t_ref
    bser = res["runs"][base["file"]]; tref = bser["tref"]; Pinv = np.linalg.inv(Phi(tref))
    grid = list(np.arange(0.0, T, 0.25)) + [T]; full = []; symp = 0.0
    for t in grid:
        M = Phi(t); s = sig(M); symp = max(symp, float(np.max(np.abs(M.T @ JS @ M - JS))) / s ** 2)
        full.append(dict(t=float(t), lnsig0=float(np.log(s)), lnsigR=float(np.log(sig(M @ Pinv))) if t >= tref else None))
    r0b = [base["r3"][0], base["r3"][1], base["w"] / 2 * 1.000001]; M = Phi(T)
    aff_end = 2 * sum(np.abs(c) for c in [M @ ux * r0b[0], M @ up * r0b[1], tan(T) * r0b[2]])
    res["full"] = dict(grid=full, Lambda_full=full[-1]["lnsigR"], lnsig0_T=full[-1]["lnsig0"], aff_f_end=[float(v) for v in aff_end],
                       lnsig0_max=max(g["lnsig0"] for g in full))
    # controls
    s0 = sig(Phi(0.0)); c_sig0 = abs(s0 - 1.0) <= 1e-12; c_symp = symp <= 1e-6
    bref = next(x for x in base["rows"] if x["t"] == tref); fref = next(x for x in bser["series"] if x["t"] == tref)
    dev = [abs(fref["aff_f"][i] - bref["aff"][i]) for i in range(4)]
    tol = [(fref["U"] if fref["U"] is not None else 0.0) + 1e-3 * fref["aff_f"][i] for i in range(4)]
    c_aff = all(dev[i] <= tol[i] for i in range(4))
    res["controls"] = dict(sigma0=s0, C_sig0=c_sig0, symp_rel_max=symp, C_symp=c_symp, aff_capd_tref=bref["aff"], aff_f_tref=fref["aff_f"],
                           aff_dev=dev, aff_tol=tol, C_aff=c_aff, PASS=bool(c_sig0 and c_symp and c_aff))
    res["secs"] = time.time() - t0
    json.dump(res, open(out, "w"), indent=1)
    c = res["controls"]
    print("FLOAT controls: sigma0 %.15f (%s) symp %.2e (%s) aff dev %s tol %s (%s) -> %s" % (s0, c_sig0, symp, c_symp,
          ["%.3e" % v for v in dev], ["%.3e" % v for v in tol], c_aff, "PASS" if c["PASS"] else "FAIL"))
    print("FLOAT full return: Lambda_full (ln sigma_max from t_ref %.4f to T_stop %.4f) = %.4f; ln sigma_max(Phi_T) = %.4f; max_t ln sigma_max(Phi_t) = %.4f; aff_f(T_stop) %s"
          % (tref, T, res["full"]["Lambda_full"], res["full"]["lnsig0_T"], res["full"]["lnsig0_max"], ["%.3e" % v for v in aff_end]))
    print("FLOAT secs %.1f" % res["secs"])


if __name__ == "__main__":
    main()
