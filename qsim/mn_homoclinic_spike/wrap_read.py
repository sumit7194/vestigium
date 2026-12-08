"""wrap_read.py: the registered readings of O1_WRAP_LOG_PREREG.md (ac6a41e) from capd/dev_out/o1_wrap/*.out, against the
float clouds of 4c46bc3 (capd/dev_out/o1_stretch/cloud_{A,B2}.tsv), plus wrap.png. Diagnostic only.
Claude Opus 5.5 (Quantum), 2026-12-08.
Usage (from qsim/mn_homoclinic_spike): ../../sims/.venv/bin/python3 -I wrap_read.py RUN.out [RUN.out ...]"""
import sys
from pathlib import Path
import numpy as np

HERE = Path(__file__).resolve().parent
CL = HERE / "capd" / "dev_out" / "o1_stretch"
TSTOP = 375.63445076275184


def cloud(tag):
    rows = [l.split() for l in open(CL / f"cloud_{tag}.tsv") if l.strip() and not l.startswith(("#", "FAIL"))]
    a = np.array([[float(x) for x in r[:2]] for r in rows]); return a[:, 0], a[:, 1]


def parse(fn):
    recs, tail = [], []
    for l in open(fn):
        if not l.startswith("WRAPLOG"):
            if l.startswith(("WRAPEND", "WRAPFAIL", "RESULT")): tail.append(l.strip())
            continue
        t = l.split(); d = {"t": float(t[5]), "h": float(t[7])}
        def grab(key, n):
            i = t.index(key); return [float(x) for x in t[i + 1:i + 1 + n]]
        d["hull"] = grab("hull", 4); d["seed"] = grab("seed", 4)
        if "dirt" in t: d["dirt"] = grab("dirt", 4); d["rmax"] = grab("rmax", 1)[0]
        if "exc" in t: d["exc"] = grab("exc", 4)
        for k, n in (("Ccond", 1), ("Bcond", 1), ("remw", 1), ("jacw", 1), ("Dw", 1), ("jacRemw", 1)):
            if k in t: d[k] = grab(k, n)[0]
        d["t6"] = grab("t6", 2)
        recs.append(d)
    return recs, tail


def first(ts, cond):
    for t, c in zip(ts, cond):
        if c: return t
    return None


def main(files):
    runs = {}
    for fn in files:
        name = Path(fn).stem; tag = "B2" if "_B2" in name else "A"
        recs, tail = parse(fn); ct, cs = cloud(tag)
        t = np.array([r["t"] for r in recs]); hull = np.array([max(r["hull"]) for r in recs])
        seed = np.array([max(r["seed"]) for r in recs])
        dirt = np.array([max(r["dirt"]) for r in recs]) if "dirt" in recs[0] else np.array([max(r["exc"]) for r in recs])
        h = np.array([r["h"] for r in recs]); sp = np.interp(t, ct, cs)
        wrap = hull / (2 * sp)
        print(f"\n== {name} ({len(recs) - 1} steps) {' | '.join(tail)}")
        print(f"  WRAP at start {wrap[0]:.3g} ; max {wrap.max():.3g} at t {t[np.argmax(wrap)]:.3f} ; at the last step {wrap[-1]:.3g} (t {t[-1]:.3f})")
        th = {}
        for k in (10, 100, 1e6):
            th[k] = first(t, wrap > k); print(f"  first t with WRAP > {k:g}: {th[k] if th[k] is not None else 'not reached'}")
        i10 = int(np.argmax(wrap > 10)) if th[10] is not None else len(t) - 1
        part = "dirt" if "dirt" in recs[0] else "exc (hull - seed; C^n: r, B private)"
        lead = "DIRT-LED" if dirt[i10] > seed[i10] else ("SEED-LED" if seed[i10] > 10 * 2 * sp[i10] else "MIXED")
        print(f"  at {'WRAP > 10' if th[10] is not None else 'the end'} (t {t[i10]:.3f}): hull {hull[i10]:.3e} seed {seed[i10]:.3e} {part} {dirt[i10]:.3e} true 2*spread {2 * sp[i10]:.3e} -> {lead}")
        fd = first(t, dirt > seed); print(f"  first t with {part.split()[0]} > seed: {fd if fd is not None else 'never'}")
        if "remw" in recs[0]:
            rs = sum(r["remw"] for r in recs[1:i10 + 1]); frac = rs / dirt[i10] if dirt[i10] > 0 else float("inf")
            kind = "REMAINDER-FED" if frac >= 0.5 else ("WRAPPING-FED" if frac <= 0.05 else "MIXED")
            print(f"  sum of step remainders to there {rs:.3e} = {frac:.3g} x dirt -> {kind}")
            cc = np.array([r["Ccond"] for r in recs]); bc = np.array([r["Bcond"] for r in recs]); jw = np.array([r["jacw"] for r in recs])
            print(f"  cond(mid C) start {cc[0]:.3g} there {cc[i10]:.3g} max {cc.max():.3g} ; cond(mid B) there {bc[i10]:.3g} max {bc.max():.3g} ; jacPhi width there {jw[i10]:.3e} max {jw.max():.3e}")
        if "Dw" in recs[0]:
            dw = np.array([r["Dw"] for r in recs]); print(f"  derivative part width: start {dw[0]:.3e} there {dw[i10]:.3e} max {dw.max():.3e}")
        t6lo = np.array([r["t6"][0] for r in recs]); print(f"  t6 lower bound: min {t6lo.min():.4g} at t {t[np.argmin(t6lo)]:.3f} ; first t with t6 lower <= 0: {first(t, t6lo <= 0)}")
        hp = h[1:]; med = float(np.median(hp)) if len(hp) else float("nan")
        print(f"  step h: median {med:.4g}, min {hp.min() if len(hp) else float('nan'):.4g} ; first t with h < 0.1 median: {first(t[1:], hp < 0.1 * med)} ; collapses below 1e-2 median: {'YES' if len(hp) and hp.min() < 1e-2 * med else 'NO'}")
        runs[name] = dict(t=t, wrap=wrap, hull=hull, seed=seed, dirt=dirt, h=h, sp=sp, th=th, done=any("DONE" in x for x in tail))
    pairs = [("c0_A", "c1_A"), ("c0_A", "cn_A"), ("dbl_c0pped2_A", "dbl_c1pped2_A_lane2")]
    for a, b in pairs:
        if a in runs and b in runs:
            ta, tb = runs[a]["th"][100], runs[b]["th"][100]
            if (runs[b]["done"] is False and runs[a]["done"]) or (ta is not None and tb is not None and ta - tb > 0.1 * TSTOP) or (ta is None and tb is not None and TSTOP - tb > 0.1 * TSTOP): v = "JETS MATTER"
            elif (ta is None and tb is None) or (ta is not None and tb is not None and abs(ta - tb) <= 0.1 * TSTOP): v = "JETS DO NOT MATTER"
            else: v = "UNCLEAR"
            print(f"\nJETS {a} vs {b}: WRAP>100 at {ta} vs {tb} -> {v}")
    try:
        import matplotlib; matplotlib.use("Agg"); import matplotlib.pyplot as plt
        fig, ax = plt.subplots(3, 1, figsize=(8, 9), sharex=True)
        for n, r in runs.items():
            ax[0].semilogy(r["t"], np.maximum(r["wrap"], 1e-3), label=n)
            if "pped2" in n or n.startswith("c0_"):
                l, = ax[1].semilogy(r["t"], np.maximum(r["hull"], 1e-6), label=f"{n} hull")
                ax[1].semilogy(r["t"], np.maximum(r["seed"], 1e-6), ":", color=l.get_color(), label=f"{n} seed")
                ax[1].semilogy(r["t"], np.maximum(r["dirt"], 1e-6), "--", color=l.get_color(), label=f"{n} dirt")
                ax[1].semilogy(r["t"], 2 * r["sp"], "-", color=l.get_color(), lw=.6, alpha=.5)
            ax[2].semilogy(r["t"][1:], np.maximum(r["h"][1:], 1e-300), label=n)
        for k in (10, 100, 1e6): ax[0].axhline(k, color="grey", lw=.5)
        ax[0].set_ylabel("WRAP"); ax[1].set_ylabel("max width (Pped2; thin = true 2 x spread; floor 1e-6)"); ax[2].set_ylabel("step h"); ax[2].set_xlabel("t")
        for a in ax: a.legend(fontsize=6, ncol=2); a.grid(alpha=.3)
        ax[0].set_title("O1 wrap log (interval sets; WRAP = hull / (2 x float cloud spread))", fontsize=9)
        fig.tight_layout(); out = HERE / "capd" / "dev_out" / "o1_wrap" / "wrap.png"; fig.savefig(out, dpi=110); print("\nPLOT", out)
    except Exception as ex:
        print("PLOT not made:", ex)


if __name__ == "__main__":
    main(sys.argv[1:])
