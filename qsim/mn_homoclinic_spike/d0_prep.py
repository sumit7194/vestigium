"""Route 3 D0 (ROUTE3_D0_PREREG.md): write the d0_main specs (float set-up only; no decision is made here).
Claude Opus 5.5 (Quantum), 2026-12-01.
The centre of node 8 (z_8 = X components 15, 16) as a Taylor polynomial in delta = beta - bbar, from the jet check's float
Chebyshev series (jet_check_x.jsonl, a = 0.04; the significant part only, the same rule as jet_check_x.read). The centre
is approximate by design: its quality changes R, never the rigour of R. Tstop = the Kerr spec's node-8 tstop.
Usage: python -I d0_prep.py stageA | stageA1 | stageA2 | stageB1 | stageB2 QSTAR | stageB3 | k2 | k4"""
import sys, os, json, math
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
from fractions import Fraction

D = os.path.join(HERE, "capd", "d0_specs"); RBALL = "23/100000000000"; TORDER = 15; TOL = "1e-14"


def series():
    R = [json.loads(l) for l in open(os.path.join(HERE, "capd", "dev_out", "jet_check_x.jsonl"))]
    rows = sorted([r for r in R if r["a"] == 0.04 and not r.get("failed")], key=lambda r: r["beta"])
    b = np.array([r["beta"] for r in rows]); Y = np.array([[float(x) for x in r["X"]] for r in rows])
    ch = [np.polynomial.Chebyshev.fit(b, Y[:, i], len(rows) - 1, domain=[-0.04, 0.04]) for i in range(Y.shape[1])]
    Cz = np.max(np.abs(np.array([c.coef for c in ch[1:]])), axis=0); plateau = float(np.median(Cz[-6:]))
    use = [k for k in range(2, len(rows)) if Cz[k] > 100 * plateau]; kmax = (max(use) + 1) if use else 3
    return [np.polynomial.Chebyshev(c.coef[:kmax], domain=[-0.04, 0.04]) for c in ch], kmax


def tstop8():
    for ln in open(os.path.join(HERE, "s2", "kerr_i", "bvp.spec")):
        p = ln.split()
        if p and p[0] == "tstop": return float(p[9]) - 2.0      # as s2run: the float return time - 2 (node 8 = the 9th map)
    raise SystemExit("no tstop")


def dec(x): return repr(float(x))


def write(name, w, qc, qthin, nset, extra=()):
    ch, kmax = series(); bbar = Fraction(w) / 2; bb = float(bbar)
    ca = [ch[15].deriv(k)(bb) / math.factorial(k) if k else ch[15](bb) for k in range(qc + 1)]
    cb = [ch[16].deriv(k)(bb) / math.factorial(k) if k else ch[16](bb) for k in range(qc + 1)]
    os.makedirs(D, exist_ok=True); fn = os.path.join(D, name)
    with open(fn, "w") as f:
        f.write("# d0 spec (ROUTE3_D0_PREREG.md), written by d0_prep.py; centre from jet_check_x.jsonl a = 0.04 (kept %d Chebyshev terms)\n" % kmax)
        f.write("field mn\nTstop %s\ntorder %d\ntol %s\nw %s\nbbar %s\nrball %s\nqcentre %d\n" % (dec(tstop8()), TORDER, TOL, str(Fraction(w)), str(bbar), RBALL, qc))
        f.write("ca " + " ".join(dec(v) for v in ca) + "\ncb " + " ".join(dec(v) for v in cb) + "\n")
        f.write("nsub 256\nqthin %d\nnset %s\n" % (qthin, " ".join(str(n) for n in nset)))
        for e in extra: f.write(e + "\n")
    print("wrote", fn); return fn


if __name__ == "__main__":
    m = sys.argv[1]
    if m == "stageA": write("stageA_w1e-2.spec", "1/100", 3, 3, [2, 3, 4])
    elif m == "stageA1": write("stageA1_w1e-2.spec", "1/100", 3, 3, [2, 3])     # amendment A1: Stage A split
    elif m == "stageA2": write("stageA2_w1e-2.spec", "1/100", 3, 3, [4])        # only on the Bridge's word
    elif m == "stageB1": write("stageB1_w3e-2.spec", "3/100", 3, 3, [4])
    elif m == "stageB2": q = int(sys.argv[2]); write("stageB2_w1e-2_q%d.spec" % q, "1/100", q, q, [q + 1])
    elif m == "stageB3": write("stageB3_w1e-3.spec", "1/1000", 3, 3, [4])
    elif m == "k2": write("k2_coverplant_w1e-2.spec", "1/100", 3, 3, [2])
    else: raise SystemExit("mode?")
