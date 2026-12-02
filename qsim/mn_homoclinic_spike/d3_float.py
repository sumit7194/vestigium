"""Route 3 D3 check 1 (ROUTE3_D0_PREREG.md, amendment D3): genuine sub-interval stretch versus the CAPD W4 excess growth.
FLOAT, DIAGNOSTIC ONLY (not rigorous). Claude Opus 5.5 (Quantum), 2026-12-02. Rule fixed in the amendment BEFORE any run.
Reference orbit and integrator: exactly d1_float.py's (node 8's centre at beta_bar 1/200, lifted; DOP853 rtol=atol=1e-13;
4x4 variational matrix Phi_t).
For each t1 in {35, 50, 75, 100}: t1a = t of the LAST W4 WID step line with t <= t1; tT = the W4 line with |t - T_stop| < 1e-5.
  S  = sigma_max(Phi_tT Phi_t1a^-1)            (genuine stretch over [t1a, T_stop], max over all directions)
  G  = exc_x(tT) / exc_x(t1a)                  (CAPD W4 excess growth, x component; the Bridge's measure)
  READING (the Bridge's): GENUINE if S/2 <= G <= 2S; WRAPPING if G >= 10 S; IN BETWEEN otherwise.
         Mine, a sub-label only: IN BETWEEN (BELOW) when G < S/2 (consistent with genuine stretch; not a separate reading).
  The headline is t1 = 100 (the Bridge's span); the other t1 are read the same way and reported.
Descriptive (not a reading): P_x = (|M| exc(t1a))_x with M = Phi_tT Phi_t1a^-1 (linear box transport of the whole excess
vector, no injection, no wrapping), and exc_x(tT)/P_x; max over a 0.25 grid in [t1a, T] of ln sigma_max(Phi_t Phi_t1a^-1).
Controls: K-rep: Lambda_full (base t_ref 5.0625 -> T_stop) equals d1_float.json's to rel 1e-9; C-id: sigma_max of the
identity transition at t1a within 1e-12 of 1; C-symp: max over the grid of ||M^T J M - J||_max / sigma_max(M)^2 <= 1e-6.
Usage: python -I d3_float.py W4_OUT D1_FLOAT_JSON OUT_JSON"""
import sys, os, json, math, time
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
from scipy.integrate import solve_ivp
import d0_probe as DP
from d1_float import RT, JS, readout

T1S = (35.0, 50.0, 75.0, 100.0); HEAD = 100.0


def reading(G, S):
    if S / 2 <= G <= 2 * S: return "GENUINE"
    if G >= 10 * S: return "WRAPPING"
    return "IN BETWEEN (BELOW)" if G < S / 2 else "IN BETWEEN"


def main():
    w4, d1j, out = sys.argv[1:4]; t0 = time.time()
    r = readout(w4); T = r["Tstop"]; bb = r["bbar"]; rows = r["rows"]
    P = DP.MN(8); f, z = P.start(bb)
    sol = solve_ivp(f.rhs, (0.0, T), np.concatenate([z, np.eye(4).ravel()]), method="DOP853", dense_output=True, **RT).sol
    Phi = lambda t: sol(t)[4:].reshape(4, 4); sig = lambda M: float(np.linalg.svd(M, compute_uv=False)[0])
    end = [x for x in rows if abs(x["t"] - T) < 1e-5]
    if not end: raise SystemExit("W4 output has no T_stop line")
    xe = end[-1]; MT = Phi(xe["t"])
    D1 = json.load(open(d1j)); tref = 5.0625
    lam = float(np.log(sig(MT @ np.linalg.inv(Phi(tref))))); lam1 = D1["full"]["Lambda_full"]
    k_rep = abs(lam - lam1) <= 1e-9 * abs(lam1)
    res = dict(T=T, tT=xe["t"], exc_T=xe["exc"], K_rep=dict(Lambda=lam, d1=lam1, PASS=k_rep), t1={})
    c_id = True; symp = 0.0
    for t1 in T1S:
        x1 = [x for x in rows if x["t"] <= t1][-1]; ta = x1["t"]; Pinv = np.linalg.inv(Phi(ta))
        c_id &= abs(sig(Phi(ta) @ Pinv) - 1.0) <= 1e-12
        M = MT @ Pinv; S = sig(M); G = xe["exc"][0] / x1["exc"][0]
        Px = float((np.abs(M) @ np.array(x1["exc"]))[0])
        grid = list(np.arange(ta, T, 0.25)) + [T]; mx = -1e9
        for t in grid:
            Mt = Phi(t) @ Pinv; s = sig(Mt); mx = max(mx, math.log(s)); symp = max(symp, float(np.max(np.abs(Mt.T @ JS @ Mt - JS))) / s ** 2)
        res["t1"][str(t1)] = dict(t1a=ta, exc_t1a=x1["exc"], lnS=math.log(S), lnG=math.log(G), G_over_S=G / S, reading=reading(G, S),
                                  P_x=Px, excT_over_Px=xe["exc"][0] / Px, max_lnsig_t1_to_t=mx)
    res["controls"] = dict(K_rep=k_rep, C_id=bool(c_id), symp_rel_max=symp, C_symp=symp <= 1e-6, PASS=bool(k_rep and c_id and symp <= 1e-6))
    res["secs"] = time.time() - t0; json.dump(res, open(out, "w"), indent=1)
    c = res["controls"]
    print("D3 FLOAT controls: K-rep Lambda %.10f vs D1 %.10f (%s); C-id %s; C-symp %.2e (%s) -> %s" % (lam, lam1, k_rep, c["C_id"], symp, c["C_symp"], "PASS" if c["PASS"] else "FAIL"))
    for t1 in T1S:
        d = res["t1"][str(t1)]
        print("D3 t1 %g (line t %.6f): ln S %.4f ; ln G %.4f (exc_x %.3e -> %.3e) ; G/S %.3g ; READING %s ; desc: exc_x(T)/P_x %.3g, max ln sigma(t1->t) %.4f"
              % (t1, d["t1a"], d["lnS"], d["lnG"], d["exc_t1a"][0], xe["exc"][0], d["G_over_S"], d["reading"], d["excT_over_Px"], d["max_lnsig_t1_to_t"]))
    h = res["t1"][str(HEAD)]
    print("D3 CHECK 1 READING (headline t1 = 100): %s%s" % (h["reading"], "" if c["PASS"] else " -- CONTROLS FAIL: INVALID"))
    print("D3 FLOAT secs %.1f" % res["secs"])


if __name__ == "__main__":
    main()
