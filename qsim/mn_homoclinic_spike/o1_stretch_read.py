"""o1_stretch_read.py: the registered readings of O1_STRETCH_DIAG_PREREG.md (1c19b73) from capd/dev_out/o1_stretch/,
applied literally, plus descriptive lines and stretch.png. Float diagnostic only. Claude Opus 5.5 (Quantum), 2026-12-08.
Usage (from qsim/mn_homoclinic_spike): ../../sims/.venv/bin/python3 -I o1_stretch_read.py"""
import math
from pathlib import Path
import numpy as np

D = Path(__file__).resolve().parent / "capd" / "dev_out" / "o1_stretch"
TSTOP = 375.63445076275184
W = {"A": 1e-2, "B2": 1e-3}
FAILED_WIDTH = {"A": "about 50 (left -2.94e-1, right 4.62e1)", "B2": "about 6.2e42"}


def load(fn):
    rows = [l.split() for l in open(fn) if l.strip() and not l.startswith(("#", "FAIL"))]
    return np.array([[float(x) for x in r] for r in rows])


def main():
    print(open(D / "control.out").read().strip().splitlines()[-1])
    curves = {}
    for tag in ("A", "B2"):
        c = load(D / f"centre_{tag}.tsv"); cl = load(D / f"cloud_{tag}.tsv")
        t, ls1, ls2, rate, t6, d2 = c[:, 0], c[:, 1], c[:, 2], c[:, 4], c[:, 5], c[:, 6]
        S = ls1[-1]; inc = np.diff(ls1); k = max(1, int(round(0.05 * len(inc))))
        top = np.sort(inc)[::-1][:k].sum(); share = top / S if S != 0 else math.inf
        build = "SPIKY" if share >= 0.5 else ("SMOOTH" if share <= 0.2 else "MIXED")
        thr = 3 * S / TSTOP; hot = t[1:][rate[1:] > thr]
        wins = []
        for x in hot:
            if wins and x - wins[-1][1] <= 0.25 + 1e-9: wins[-1][1] = x
            else: wins.append([x - 0.25, x])
        crosses = any(l.startswith("FAIL") and "t6<=0" in l for l in open(D / f"cloud_{tag}.tsv"))
        head = [l for l in open(D / f"cloud_{tag}.tsv") if l.startswith("# cloud")][0].strip()
        mint6 = float(head.split("min t6 over all true points ")[1].split()[0])
        imin = int(np.argmin(t6)); dmed = float(np.median(d2))
        print(f"\n== {tag} (w {W[tag]:g})")
        print(f"  S (direction-1 log-stretch at T_stop) {S:.6f} ; direction 2 {ls2[-1]:.6f} ; max of direction 1 along t {ls1.max():.4f} at t {t[np.argmax(ls1)]:.2f}")
        print(f"  build-up (registered rule): top 5% of {len(inc)} steps carry {top:.4f} = {share:.1f} x S -> {build}")
        print(f"  windows with rate > 3 S/T_stop = {thr:.2e}: {len(wins)} windows, {sum(b - a for a, b in wins):.2f} time units in total; {', '.join(f'[{a:.2f}, {b:.2f}]' for a, b in wins)}")
        print(f"  centre min t6 {t6.min():.4f} at t {t[imin]:.2f} ; ||D2f|| there {d2[imin]:.3g}, median {dmed:.3g}, max {d2.max():.3g} at t {t[np.argmax(d2)]:.2f}")
        print(f"  cloud: {head[2:]}")
        print(f"  cloud CROSSES t6<=0: {'YES' if crosses else 'NO'} ; max spread {cl[:, 1].max():.3e} at t {cl[np.argmax(cl[:, 1]), 0]:.2f} ; spread at T_stop {cl[-1, 1]:.3e}")
        e = W[tag] * math.exp(S); emax = W[tag] * math.exp(ls1.max())
        print(f"  w e^S {e:.3e} (w e^max {emax:.3e}) beside the enclosure at failure {FAILED_WIDTH[tag]} ; Neon's gamma T ~ 105 beside S {S:.3f}")
        if crosses or (mint6 < 1e-2 and d2[imin] > 100 * dmed): ptr = "a rewrite of the radicand"
        elif build == "SPIKY": ptr = "a cut at one bad place"
        elif e >= 1e-2: ptr = "legs needed"
        else: ptr = "the enclosure's own wrapping"
        print(f"  POINTER (registered rule, literal) {tag}: {ptr}")
        curves[tag] = (t, ls1, ls2, t6, cl)
    try:
        import matplotlib; matplotlib.use("Agg"); import matplotlib.pyplot as plt
        fig, ax = plt.subplots(3, 1, figsize=(7.5, 8), sharex=True)
        for tag, (t, ls1, ls2, t6, cl) in curves.items():
            ax[0].plot(t, ls1, label=f"{tag} direction 1"); ax[0].plot(t, ls2, "--", label=f"{tag} direction 2")
            ax[1].semilogy(cl[:, 0], np.maximum(cl[:, 1], 1e-300), label=f"{tag} cloud spread (w {W[tag]:g})")
            ax[2].plot(t, t6, label=f"{tag} centre t6")
        ax[0].set_ylabel("log-stretch"); ax[1].set_ylabel("max distance"); ax[2].set_ylabel("t6 = x^2-1+y^2"); ax[2].set_xlabel("t")
        for a in ax: a.legend(fontsize=7); a.grid(alpha=.3)
        ax[0].set_title("O1 orbit, float diagnostic (not certified)", fontsize=9)
        fig.tight_layout(); fig.savefig(D / "stretch.png", dpi=110); print("\nPLOT", D / "stretch.png")
    except Exception as ex:
        print("PLOT not made:", ex)


if __name__ == "__main__":
    main()
