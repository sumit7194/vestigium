"""Route-1 D5: write the r1_dev `bvp` spec (development only). Claude Opus 5.5 (Quantum), 2026-11-29.
Inputs: S2's certified Kerr half-BVP spec (X(0) at 40 digits, tstop, T), d5_float.json (X'(0)), D3's parametric
fixed-point centre, and the D4-A4 lemma bounds (rigorous upper bounds, rounded UP here; deltastar rounded DOWN).
The centre Xbar(bm) = X(0) + bm X'(0) is approximate by design (the parametric Krawczyk validates it).
Usage: python d5_spec.py d5_float.json lem.out out.spec [h_index]"""
import sys, json, re
import mpmath as mp
mp.mp.dps = 50


def readspec(fn):
    kv = {}
    for ln in open(fn):
        p = ln.split()
        if p: kv[p[0]] = p[1:]
    return kv


def lemval(txt, key, idx):
    for ln in txt.splitlines():
        if ln.startswith(key):
            return mp.mpf(ln.split()[idx])
    raise KeyError(key)


def up(x, d=6): return mp.nstr(mp.ceil(x * mp.mpf(10) ** (d - 1 - int(mp.floor(mp.log10(x))))) / mp.mpf(10) ** (d - 1 - int(mp.floor(mp.log10(x)))), 30)
def dn(x, d=6): return mp.nstr(mp.floor(x * mp.mpf(10) ** (d - 1 - int(mp.floor(mp.log10(x))))) / mp.mpf(10) ** (d - 1 - int(mp.floor(mp.log10(x)))), 30)


def main():
    fl = json.load(open(sys.argv[1])); lem = open(sys.argv[2]).read(); hi = int(sys.argv[4]) if len(sys.argv) > 4 else 0
    S = readspec(fl["spec"]); m = int(S["m"][0]); Xp = [mp.mpf(v) for v in fl["runs"][hi]["Xprime"]]
    b0, b1 = mp.mpf(0), mp.mpf("1e-8"); bm = (b0 + b1) / 2
    X0 = [mp.mpf(S["ubar"][0])] + [mp.mpf(v) for v in S["z"]]
    Xb = [x + bm * xp for x, xp in zip(X0, Xp)]
    Kline = [ln for ln in lem.splitlines() if ln.startswith("K L ")][0].split()
    L = mp.mpf(Kline[2]); dstar = mp.mpf(Kline[Kline.index("deltastar") + 1])
    Hl = [ln for ln in lem.splitlines() if ln.startswith("H beta ")][0].split()
    Hb, Huu, Hub = mp.mpf(Hl[2]), mp.mpf(Hl[Hl.index("uu") + 1]), mp.mpf(Hl[Hl.index("ubeta") + 1])
    s = lambda v: mp.nstr(v, 40, min_fixed=-mp.inf, max_fixed=mp.inf)
    lines = ["# D5 development spec (Kerr end, beta in [0, 1e-8]); written by d5_spec.py", "order 15", "tol 1e-14", "m %d" % m,
             "b0 0", "b1 1e-8", "T " + " ".join(S["T"]), "L " + up(L), "Hbeta " + up(Hb), "Huu " + up(Huu), "Hubeta " + up(Hub),
             "deltastar " + dn(dstar), "rlem 3e-8", "Tfp 105.61627226958606",
             "xbar 2.7500000057962420", "pxbar 0", "ctx 1.15924840", "ctp 0",
             "ubar " + s(Xb[0]), "uprime " + s(Xp[0]),
             "z " + " ".join(s(v) for v in Xb[1:]), "zprime " + " ".join(s(v) for v in Xp[1:]),
             "tstop " + " ".join(S["tstop"])]
    open(sys.argv[3], "w").write("\n".join(lines) + "\n")
    print("wrote", sys.argv[3], "L", up(L), "deltastar", dn(dstar), "u'", s(Xp[0]))


if __name__ == "__main__":
    main()
