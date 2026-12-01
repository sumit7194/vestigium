"""Self-test of d0_grade_p1.py (amendment A2b) on synthetic WID series with known verdicts. Usage: python3 -I d0_grade_p1_test.py"""
import math, os, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import d0_grade_p1 as G

def write(fn, rows):
    with open(fn, "w") as f:
        for s, (t, h, hull, aff, exc, J) in enumerate(rows, 1):
            f.write(f"WID step step {s} t {t:.6f} h {h:.3e} hull " + " ".join(f"{v:.3e}" for v in hull) + " aff "
                    + " ".join(f"{v:.3e}" for v in aff) + " exc " + " ".join(f"{v:.3e}" for v in exc) + " "
                    + " ".join(f"J{k} w {a:.3e} mag {b:.3e}" for k, (a, b) in J.items()) + "\n")

R = []
for i in range(200):
    t = i + 1.0; g = 1e-6 * math.exp(0.05 * t) * (math.exp(0.5 * (t - 170)) if t > 170 else 1)
    R.append((t, 1.0, [1e-2 + g, g, 1e-2, 1e-2], [1e-2] * 4, [g] * 4, {1: (0.1, 1), 2: (0.2, 0.3)}))
D = [(i + 1.0, 1.0 if i < 150 else 1e-3, [1e-2] * 4, [1e-2] * 4, [1e-4 * (1 + 1e-3 * i)] * 4, {1: (0.1, 1), 2: (0.2, 0.3)}) for i in range(200)]
E = [(i + 1.0, 1.0, [1e-2] * 4, [1e-2] * 4, [1e-4] * 4, {1: (0.1, 1), 2: (0.2 * (1 + 0.5 * i), 0.3)}) for i in range(200)]
X = [(i + 1.0, 1.0, [1e-2] * 4, [1e-2] * 4, [1e-4 * math.exp(0.01 * i)] * 4, {1: (0.1, 1), 2: (0.2, 0.3)}) for i in range(200)]
want = {"right": (R, "RIGHT"), "wrong_d": (D, "WRONG (d)"), "wrong_e": (E, "WRONG (e)"), "cant": (X, "CANT_TELL")}
ok = True
with tempfile.TemporaryDirectory() as d:
    for name, (rows, v) in want.items():
        fn = os.path.join(d, name + ".out"); write(fn, rows)
        got = G.grade(G.parse(fn))[1]; good = got.startswith(v)
        ok &= good; print(f"{name}: want {v}, got {got}: {'ok' if good else 'WRONG'}")
print("GRADER SELFTEST", "PASS" if ok else "FAIL"); sys.exit(0 if ok else 1)
