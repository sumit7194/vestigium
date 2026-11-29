"""Route-1 D5d: float X''(0) = (X(h)+X(-h)-2X(0))/h^2 from d5_float.solve (NOT rigorous; development only). Claude Opus 5.5 (Quantum), 2026-11-30.
Genuine size of X''(0) at the Kerr end, to compare with the width of the enclosed X' over beta in [0, 1e-8]."""
import sys, numpy as np
sys.path.insert(0, '.')
from d5_float import readspec, solve, SPEC
S = readspec(SPEC); m = int(S["m"][0]); T = np.array([float(v) for v in S["T"]]).reshape(2, 2); ut = T[:, 0]
X0 = np.array([float(S["ubar"][0])] + [float(v) for v in S["z"]])
Xz, _, _ = solve(0.0, X0, ut, m)
for h in (1e-6, 3e-6, 1e-5):
    Xp, _, _ = solve(h, X0, ut, m); Xm, _, _ = solve(-h, X0, ut, m)
    X2 = (Xp + Xm - 2 * Xz) / h**2; X1 = (Xp - Xm) / (2 * h)
    print("h %g" % h, "u'' %.3e" % X2[0], " ".join("z%d''(%.3e,%.3e)" % (i + 1, X2[1 + 2*i], X2[2 + 2*i]) for i in range(m - 1)), flush=True)
