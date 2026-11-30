"""Option 0 driver (OPTION0_PREREG.md): S2's rigorous chain (fp -> cone -> bvp, capd/o0_main = capd/s2_main.cpp v4,
guard-built and build-stamped) at explicit beta values, with Tier-1 dumps of every certifying pass.
Claude Opus 5.5 (Quantum), 2026-11-30.

It REUSES s2run.py's stage functions unchanged (stage_fp, stage_cone, stage_bvp: the float guesses, the point pass,
the mpmath refinement and the certifying pass, all decisions made by o0_main in MPFR intervals). Three things are
substituted, by assignment into s2run's module namespace, and nothing else:
  (1) s2run.beta_str -> the registered exact rational of the point ("1/1000", ...) (S2 knew only 0 and 3/100);
  (2) s2run.float_sym -> the same Newton loop, but started from the float t-scan's continuation (float_scan_t.solve,
      m = 9, steps <= 2.5e-3 from the nearest scan point), since S2's start (the beta = 0.03 S1 file) is too far away;
  (3) s2run.run -> the same subprocess call, plus argv[3] = <stage>.dump for the certifying passes (fp/cone/bvp.spec),
      as S2's v4 rerun (s2v4/run_chain.sh) did, so that tier1 can re-check every decision.
Usage: python -I o0run.py point LABEL     (LABEL in BETAS; per-stage checkpoints in o0/LABEL/)
       python -I o0run.py repro           (control c0: beta = 3/100 from S2's committed refined specs)"""
import sys, os, json, time, math, re, subprocess
from fractions import Fraction
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
import s1, s2run
from float_scan_t import solve as fsolve

BIN = "o0_main"; O0 = os.path.join(HERE, "o0"); M = 9; STEP = 2.5e-3
BETAS = {"p1e-3": "1/1000", "m1e-3": "-1/1000", "p3e-3": "3/1000", "m3e-3": "-3/1000",
         "p1e-2": "1/100", "m1e-2": "-1/100", "m3e-2": "-3/100"}
CUR = {}


def beta_str(beta):
    assert abs(beta - float(Fraction(CUR["s"]))) == 0.0, (beta, CUR)
    return CUR["s"]


def run_dump(binname, mode, spec, out):
    if os.path.basename(spec) not in ("fp.spec", "cone.spec", "bvp.spec"):
        return ORIG_RUN(binname, mode, spec, out)
    t0 = time.time(); dmp = spec[:-len(".spec")] + ".dump"
    r = subprocess.run([os.path.join(s2run.CAPD, binname), mode, spec, dmp], capture_output=True, text=True)
    open(out, "w").write(r.stdout + ("\nSTDERR\n" + r.stderr if r.stderr.strip() else ""))
    print("  %s %s rc %d (%.0f s) dump %s" % (mode, os.path.basename(spec), r.returncode, time.time() - t0, os.path.basename(dmp)), flush=True)
    if r.returncode not in (0, 3): raise RuntimeError("o0_main failed: " + r.stdout[-500:])
    return r.stdout, r.returncode


def start_X(beta):
    scan = [json.loads(l) for l in open(os.path.join(HERE, "capd", "dev_out", "float_scan_t.jsonl"))]
    pts = {r["beta"]: np.array([float(x) for x in r["X"]]) for r in scan if r["kind"] == "main" and not r.get("failed")}
    b0 = min(pts, key=lambda b: abs(b - beta)); X = pts[b0]; n = max(1, math.ceil(abs(beta - b0) / STEP - 1e-12))
    for i in range(1, n + 1):
        b = b0 + (beta - b0) * i / n; r = fsolve(b, X, M)
        if r is None: raise RuntimeError("float continuation failed at beta %g" % b)
        X = np.array([float(x) for x in r["X"]])
    print("  float start: continued %d step(s) from scan beta %+.4f" % (n, b0), flush=True)
    return X


def float_sym(f, fpr, beta):
    """s2run.float_sym's Newton loop (unchanged), from the continuation start; returns (X, Jm, Ts, m)."""
    fp = np.array(fpr["float_fp"]); vu = np.array(fpr["float_vu"]); m = M
    X = start_X(beta); Dm = 2 * m - 1
    for it in range(14):
        w = [fp + X[0] * vu] + list(X[1:].reshape(m - 1, 2)); R = np.zeros(Dm); Jm = np.zeros((Dm, Dm)); Js = []; Ts = []
        for i in range(m):
            o = s1.Pstep(f, w[i]); Js.append(o[2]); Ts.append(o[1])
            if i < m - 1: R[2 * i:2 * i + 2] = o[0] - w[i + 1]
            else: R[Dm - 1] = o[0][1]
        Jm[0:2, 0] = Js[0] @ vu
        for i in range(m - 1):
            col = 1 + 2 * i; Jm[2 * i:2 * i + 2, col:col + 2] = -np.eye(2)
            if 2 * i + 2 < Dm - 1: Jm[2 * i + 2:2 * i + 4, col:col + 2] = Js[i + 1]
            else: Jm[Dm - 1, col:col + 2] = Js[i + 1][1]
        if np.max(np.abs(R)) < 1e-14: break
        X = X - np.linalg.solve(Jm, R)
    print("  float BVP residual %.2e after %d iterations" % (float(np.max(np.abs(R))), it + 1), flush=True)
    return X, Jm, Ts, m


ORIG_RUN = s2run.run
s2run.beta_str = beta_str; s2run.float_sym = float_sym; s2run.run = run_dump


def point(label):
    CUR["s"] = BETAS[label]; beta = float(Fraction(CUR["s"])); D = os.path.join(O0, label); os.makedirs(D, exist_ok=True)
    t0 = time.time(); print("OPTION0 point %s beta %s (%.6g) binary %s" % (label, CUR["s"], beta, BIN), flush=True)
    summ = dict(label=label, beta=CUR["s"])
    try:
        f = s2run.flow_for("true", beta)
        fpr = s2run.stage_fp(D, BIN, f, beta); summ["fp"] = fpr["result"]; print("  fp", fpr["result"], "rho", fpr["rho"], flush=True)
        cr = s2run.stage_cone(D, BIN, beta, fpr); summ["cone"] = cr["result"]; print("  cone", cr["result"], "L", cr.get("L"), "deltastar", cr.get("deltastar"), flush=True)
        br = s2run.stage_bvp(D, BIN, f, beta, fpr, cr); summ.update(bvp=br["krawczyk"], v_x=br["v_x"], v_px=br["v_px"], v=br.get("v"))
        print("  bvp", br["krawczyk"], "v_x", br["v_x"], "v_px", br["v_px"], flush=True)
    except Exception as e:                                             # a failed stage is a finding, recorded as is
        summ["error"] = "%s: %s" % (type(e).__name__, e); print("  STOPPED:", summ["error"], flush=True)
    summ["wall_s"] = time.time() - t0; json.dump(summ, open(os.path.join(D, "summary.json"), "w"), indent=1)
    print("DONE %s %.0f s" % (label, summ["wall_s"]), flush=True)


def repro():
    """control c0: rerun S2's certifying passes at beta = 3/100 from the committed refined specs with o0_main; the dumps
    must be byte-identical to s2v4/mn/*.dump, and the .out identical apart from lines carrying wall times."""
    D = os.path.join(O0, "c0_mn"); os.makedirs(D, exist_ok=True); res = {}
    for st in ("fp", "cone", "bvp"):
        spec = os.path.join(HERE, "s2", "mn", st + ".spec"); out = os.path.join(D, st + ".out"); dmp = os.path.join(D, st + ".dump")
        t0 = time.time()
        r = subprocess.run([os.path.join(s2run.CAPD, BIN), st, spec, dmp], capture_output=True, text=True)
        open(out, "w").write(r.stdout + ("\nSTDERR\n" + r.stderr if r.stderr.strip() else ""))
        ref_o = os.path.join(HERE, "s2v4", "mn", st + ".out"); ref_d = os.path.join(HERE, "s2v4", "mn", st + ".dump")
        strip = lambda fn: [l for l in open(fn).read().splitlines() if " wall " not in l]   # RUN lines kept: same spec paths
        same_d = open(dmp, "rb").read() == open(ref_d, "rb").read(); same_o = strip(out) == strip(ref_o)
        res[st] = dict(rc=r.returncode, dump_identical=same_d, out_identical_except_wall=same_o, wall_s=time.time() - t0)
        print("c0 %s rc %d dump identical %s out identical (except wall lines) %s (%.0f s)" % (st, r.returncode, same_d, same_o, time.time() - t0), flush=True)
    res["REPRODUCED"] = all(v["dump_identical"] and v["out_identical_except_wall"] and v["rc"] in (0, 3) for v in res.values())
    json.dump(res, open(os.path.join(D, "c0.json"), "w"), indent=1); print("c0 REPRODUCED:", res["REPRODUCED"], flush=True)
    return res["REPRODUCED"]


if __name__ == "__main__":
    if sys.argv[1] == "point": point(sys.argv[2])
    elif sys.argv[1] == "repro": sys.exit(0 if repro() else 4)
