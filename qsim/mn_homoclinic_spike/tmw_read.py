"""tmw_read.py: the readings of TM_WALL_DEMO_PREREG.md (14be6fd, amendments 1-2) from capd/dev_out/tmw/r_*.out, plus tmw.png.
Float prototype results; diagnostic only. Claude Opus 5.5 (Quantum), 2026-12-09.
Usage (from qsim/mn_homoclinic_spike): ../../sims/.venv/bin/python3 -I tmw_read.py"""
import re
from pathlib import Path
import numpy as np

D = Path(__file__).resolve().parent / "capd" / "dev_out" / "tmw"


def load(fn):
    t, rx, rj, end = [], [], [], None
    for l in open(fn):
        if l.startswith("TMW t"):
            s = l.split(); t.append(float(s[2])); rx.append(float(s[8])); rj.append(float(s[14]))
        elif l.startswith(("TMWEND", "TMWFAIL")): end = l.strip()
    if end is None: return None
    m = re.search(r"wall ([0-9.]+) s", end); ok = end.startswith("TMWEND")
    ft = None if ok else float(re.search(r"at t ([0-9.]+)", end).group(1))
    rx, rj = np.array(rx), np.array(rj)
    return dict(t=np.array(t), rx=rx, rj=rj, ok=ok, ft=ft, wall=float(m.group(1)), wx=np.nanmax(rx) if len(rx) else np.nan, wj=np.nanmax(rj) if len(rj) else np.nan)


def main():
    res = {}
    for f in D.glob("r_*.out"):
        parts = f.stem.split("_")[1:]
        key = tuple(int(x) for x in parts[:3]); opt = "_".join(parts[3:])
        r = load(f)
        if r: res[(key, opt)] = r
    print("(N, k): pieces done ; all reach T_stop ; worst rx ; worst rJ ; total wall")
    keeps = {}
    for N in (4, 6, 8):
        for K in (1, 2, 4, 8, 16):
            P = [res.get(((N, K, J), "")) for J in range(K)]
            if any(p is None for p in P): print(f"  N {N} k {K:>2}: {sum(p is None for p in P)} of {K} not done"); continue
            allok = all(p["ok"] for p in P); wx = max(p["wx"] for p in P); wj = max(p["wj"] for p in P); wall = sum(p["wall"] for p in P)
            ft = min((p["ft"] for p in P if not p["ok"]), default=None)
            kp = allok and wx <= 3 and wj <= 3; keeps[(N, K)] = (kp, wx, wj, wall)
            print(f"  N {N} k {K:>2}: {'all reach T_stop' if allok else f'FAILS (earliest t {ft})'} ; worst rx {wx:.4g} ; worst rJ {wj:.4g} ; wall {wall:.1f} s -> {'KEEPS' if kp else 'does not keep'}")
    for N in (4, 6, 8):
        ks = [K for K in (1, 2, 4, 8, 16) if keeps.get((N, K), (False,))[0]]
        print(f"SMALLEST KEEPING k at N {N}: {ks[0] if ks else 'none up to 16'}")
    kk = [(v[3], N, K) for (N, K), v in keeps.items() if v[0]]
    if kk: c = min(kk); print(f"CHEAPEST KEEPING (N, k): ({c[1]}, {c[2]}) at {c[0]:.1f} s in all")
    a = keeps.get((8, 16)); b = res.get(((1, 1, 0), ""))
    if a: print(f"CONTROL A (N 8, k 16, both <= 1.5): worst rx {a[1]:.4g}, rJ {a[2]:.4g} -> {'PASS' if a[0] and a[1] <= 1.5 and a[2] <= 1.5 else 'FAIL'}")
    if b: fails = (not b["ok"]) or b["wj"] > 10
    if b: print(f"CONTROL B (N 1, k 1 must fail): {'reaches T_stop' if b['ok'] else 'fails at t ' + str(b['ft'])} ; worst rx {b['wx']:.4g}, rJ {b['wj']:.4g} -> {'FAILS as required (PASS)' if fails else 'KEEPS (control INVALID)'}")
    for (key, opt), r in sorted(res.items()):
        if opt: print(f"DESCRIPTIVE {key} {opt}: {'reaches T_stop' if r['ok'] else 'fails at t ' + str(r['ft'])} ; worst rx {r['wx']:.4g} ; worst rJ {r['wj']:.4g} ; wall {r['wall']:.1f} s")
    try:
        import matplotlib; matplotlib.use("Agg"); import matplotlib.pyplot as plt
        fig, ax = plt.subplots(2, 1, figsize=(7.5, 7.5))
        for N, mk in ((4, "o"), (6, "s"), (8, "^")):
            Ks = [K for K in (1, 2, 4, 8, 16) if (N, K) in keeps]
            ax[0].loglog(Ks, [keeps[(N, K)][1] for K in Ks], mk + "-", label=f"N {N} worst rx")
            ax[0].loglog(Ks, [keeps[(N, K)][2] for K in Ks], mk + "--", label=f"N {N} worst rJ")
        ax[0].axhline(3, color="grey", lw=.5); ax[0].axhline(1, color="k", lw=.5); ax[0].set_xlabel("slices k"); ax[0].set_ylabel("worst ratio (enclosure / truth)"); ax[0].legend(fontsize=6, ncol=2)
        for key, lab in (((1, 1, 0), "N 1 k 1 (lever 1 off)"), ((8, 1, 0), "N 8 k 1 (lever 3 off)"), ((6, 4, 0), "N 6 k 4 J 0")):
            r = res.get((key, ""))
            if r: ax[1].semilogy(r["t"], np.maximum(r["rx"], 1e-3), label=lab + " rx"); ax[1].semilogy(r["t"], np.maximum(r["rj"], 1e-3), "--", label=lab + " rJ")
        ax[1].set_xlabel("t"); ax[1].set_ylabel("ratio"); ax[1].legend(fontsize=6); ax[1].axhline(3, color="grey", lw=.5)
        for a_ in ax: a_.grid(alpha=.3)
        ax[0].set_title("Three levers on node 8's orbit (float prototype, beta curve; NOT rigorous)", fontsize=9)
        fig.tight_layout(); fig.savefig(D / "tmw.png", dpi=110); print("PLOT", D / "tmw.png")
    except Exception as ex:
        print("PLOT not made:", ex)


if __name__ == "__main__":
    main()
