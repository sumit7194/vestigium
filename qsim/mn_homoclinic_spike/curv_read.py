"""curv_read.py: amendment 1 C of O1_WRAP_LOG_PREREG.md (562bdf5). Affine fit of the float cloud's state on the initial box
offset z at each saved t; max residual against the cloud width; bending direction from a quadratic fit of the residual's
main component (z scaled by r3, so directions are in box units: a, b, beta). Float, diagnostic only.
Claude Opus 5.5 (Quantum), 2026-12-08. Usage: ../../sims/.venv/bin/python3 -I curv_read.py capd/dev_out/o1_wrap/snap_A.tsv ..."""
import sys
import numpy as np

for fn in sys.argv[1:]:
    rows = [l.split() for l in open(fn) if l[:1].isdigit() and len(l.split()) == 9]
    a = np.array([[float(x) for x in r] for r in rows])
    print(f"== {fn}")
    for t in sorted(set(a[:, 4])):
        m = a[a[:, 4] == t]; Z = m[:, 1:4]; X = m[:, 5:9]
        s = np.abs(Z).max(axis=0); Zs = Z / s
        D = np.hstack([np.ones((len(Zs), 1)), Zs]); coef, *_ = np.linalg.lstsq(D, X, rcond=None); R = X - D @ coef
        width = (X.max(axis=0) - X.min(axis=0)).max(); rmax = np.abs(R).max()
        U, S, Vt = np.linalg.svd(R, full_matrices=False); v = Vt[0]; r1 = R @ v
        q = [Zs[:, i] * Zs[:, j] for i in range(3) for j in range(i, 3)]
        Dq = np.column_stack([np.ones(len(Zs)), Zs] + q); cq, *_ = np.linalg.lstsq(Dq, r1, rcond=None)
        Qm = np.zeros((3, 3)); k = 4
        for i in range(3):
            for j in range(i, 3):
                Qm[i, j] = Qm[j, i] = cq[k] if i == j else cq[k] / 2; k += 1
        ev, evec = np.linalg.eigh(Qm); top = evec[:, np.argmax(np.abs(ev))]
        rq = r1 - Dq @ cq; frac = rmax / width
        read = "FLAT" if frac <= 0.01 else ("BENT" if frac >= 0.10 else "SOME")
        print(f"  t {t:.6f}: width {width:.4e} affine max residual {rmax:.4e} = {frac:.3%} of width -> {read}; "
              f"residual sv {S[0]:.3e} {S[1]:.3e} ; quadratic fit leaves {np.abs(rq).max():.3e} ; "
              f"bending direction (a, b, beta) in box units {np.round(top, 3).tolist()} (|eig| {np.abs(ev).max():.3e}) ; output direction {np.round(v, 3).tolist()}")
