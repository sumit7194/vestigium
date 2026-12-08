"""split_read.py: the registered readings of O1_SPLIT_LADDER_PREREG.md (363ab85) from capd/dev_out/o1_split/, plus split.png.
Diagnostic only. Claude Opus 5.5 (Quantum), 2026-12-08.
Usage (from qsim/mn_homoclinic_spike): ../../sims/.venv/bin/python3 -I split_read.py [K ...]   (default 1 2 4 8 16 32)"""
import math
import sys
from pathlib import Path
import numpy as np

D = Path(__file__).resolve().parent / "capd" / "dev_out" / "o1_split"
TSTOP = 375.63445076275184; W = 1e-2


def piece(K, J):
    p, c = D / f"p_{K}_{J}.out", D / f"cl_{K}_{J}.tsv"
    if not p.exists() or not c.exists(): return None
    t, hull, z2, end, wall, done = [], [], None, None, None, False
    for l in open(p):
        s = l.split()
        if l.startswith("PIECE"): z2 = (float(s[6]), float(s[7]))
        elif l.startswith("WRAPLOG"):
            t.append(float(s[5])); i = s.index("hull"); hull.append(max(float(x) for x in s[i + 1:i + 5]))
        elif l.startswith(("WRAPEND", "WRAPFAIL")): end = float(s[s.index("t") + 1]); wall = float(s[s.index("wall") + 1])
        elif l.startswith("RESULT"): done = "DONE" in l
    if end is None: return None
    cl = np.array([[float(x) for x in l.split()[:2]] for l in open(c) if l[:1].isdigit()])
    t = np.array(t); hull = np.array(hull); sp = np.interp(t, cl[:, 0], cl[:, 1]); wrap = hull / (2 * np.maximum(sp, 1e-300))
    return dict(K=K, J=J, z2=z2, t=t, wrap=wrap, end=end, wall=wall, done=done)


def main(Ks):
    rows = []; worst = {}
    for K in Ks:
        P = [piece(K, J) for J in range(K)]
        if any(x is None for x in P): print(f"K {K}: {sum(x is None for x in P)} of {K} pieces not finished"); continue
        r3 = None
        for l in open(D / f"p_{K}_0.out"):
            if l.startswith("PIECE"): r3 = float(l.split()[10])
        z = sorted(x["z2"] for x in P)
        ok = z[0][0] <= -r3 and z[-1][1] >= r3 and all(z[i][1] >= z[i + 1][0] for i in range(len(z) - 1))
        fails = [x for x in P if not x["done"]]; wp = min(fails, key=lambda x: x["end"]) if fails else max(P, key=lambda x: x["wrap"].max())
        tw = wp["end"] if fails else TSTOP
        w40 = float(np.interp(40.0, wp["t"], wp["wrap"])) if wp["t"][-1] >= 40 else float("nan")
        wall = sum(x["wall"] for x in P)
        print(f"K {K:>2}: union {'OK' if ok else 'FAIL'} ; {len(fails)} of {K} pieces fail ; worst piece J {wp['J']} {'fails at' if fails else 'survives to'} t {tw:.4f} ;"
              f" WRAP at t 40 {w40:.3g}, at its last step {wp['wrap'][-1]:.3g} ; total wall {wall:.1f} s (mean {wall / K:.1f} s/piece)")
        worst[K] = (tw, bool(fails), wall, P, wp); rows.append((K, W / K, tw, bool(fails), wall))
    if 1 in worst:
        t1 = worst[1][0]; print(f"CONTROL C1 k = 1 fails at {t1:.6f} (wrap log 40.867913): {'PASS' if abs(t1 - 40.867913) <= 1e-3 else 'FAIL'}")
    if rows:
        allsurv = [r for r in rows if not r[3]]
        t1, tK = rows[0][2], rows[-1][2]
        brk = "YES" if allsurv else ("NO" if abs(tK - t1) < 1 else "PARTLY")
        print(f"SPLITTING BREAKS THE LOOP: {brk} (worst failure t from {t1:.3f} at K {rows[0][0]} to {tK:.3f} at K {rows[-1][0]})")
        fl = [r for r in rows if r[3]]
        if len(fl) >= 2:
            x = np.log([r[1] for r in fl]); y = np.array([r[2] for r in fl]); A = np.vstack([np.ones_like(x), x]).T
            (a, b), *_ = np.linalg.lstsq(A, y, rcond=None); res = np.abs(y - A @ np.array([a, b])).max()
            ws = math.exp((TSTOP - a) / b) if b != 0 else float("nan"); ks = W / ws if ws == ws else float("nan")
            mean = rows[-1][4] / rows[-1][0]; rel = "UNRELIABLE" if res > 10 else "usable"
            print(f"SCALING (ESTIMATE): t_fail = {a:.3f} + {b:.3f} ln(width) ; 1/gamma_eff = {-b:.3f} (gamma_eff {(-1 / b) if b else float('nan'):.4f} per time unit) ; max residual {res:.2f} -> {rel}")
            print(f"  T_stop would need piece width {ws:.3e} = about {ks:.3g} pieces ; cost about {ks * mean / 3600:.3g} core-h at {mean:.1f} s/piece (ESTIMATE)")
    try:
        import matplotlib; matplotlib.use("Agg"); import matplotlib.pyplot as plt
        fig, ax = plt.subplots(2, 1, figsize=(7.5, 8))
        for K, (tw, f, wall, P, wp) in worst.items():
            ax[0].scatter([W / K] * len(P), [x["end"] if not x["done"] else TSTOP for x in P], s=8, color="grey", alpha=.5)
            ax[1].semilogy(wp["t"], np.maximum(wp["wrap"], 1e-3), label=f"K {K} worst J {wp['J']}")
        ax[0].plot([r[1] for r in rows], [r[2] for r in rows], "o-", label="worst piece")
        ax[0].axhline(TSTOP, color="k", lw=.5); ax[0].set_xscale("log"); ax[0].set_xlabel("piece width in beta"); ax[0].set_ylabel("survival t"); ax[0].legend(fontsize=7)
        for k in (10, 100, 1e6): ax[1].axhline(k, color="grey", lw=.5)
        ax[1].set_xlabel("t"); ax[1].set_ylabel("WRAP (worst piece)"); ax[1].legend(fontsize=7)
        for a_ in ax: a_.grid(alpha=.3)
        ax[0].set_title("O1 split ladder (C0 Pped2, double; diagnostic)", fontsize=9)
        fig.tight_layout(); fig.savefig(D / "split.png", dpi=110); print("PLOT", D / "split.png")
    except Exception as ex:
        print("PLOT not made:", ex)


if __name__ == "__main__":
    main([int(k) for k in sys.argv[1:]] or [1, 2, 4, 8, 16, 32])
