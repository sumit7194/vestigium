"""Self-test of o1_read_v2.py: the cases of o1_read_test.py, plus the REAL "KV8 v8" line of the O1 run (copied from
capd/dev_out/o1/o1_run2.log, line 12), which o1_read_v2 must parse and o1_read must fail on. Usage: python -I o1_read_v2_test.py"""
import os, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import o1_read_v2 as R; import o1_read as OLD
d = tempfile.mkdtemp(); ok = True
def w(name, txt): p = os.path.join(d, name); open(p, "w").write(txt); return p
def check(label, got, want):
    global ok; good = got.startswith(want) if isinstance(want, str) else got == want; ok &= good
    print(label, "ok" if good else "WRONG", "->", got)

# controls
WID = "WID step step 1 t 1.0 h 1 hull 1 0 0 0\nWIDEND timemap steps 1\n"
rkp = w("ref_kp", WID + "WIDWALL 1.0 s\n"); rkr = w("ref_kr", WID + "WIDPOINCARE return time w 1\nPASS diag set order 2 wall 1800.0 s\n")
cd = os.path.join(d, "c"); os.makedirs(cd)
open(os.path.join(cd, "o1_kp.out"), "w").write("SET0 pped2\n" + WID + "WIDWALL 9.9 s\n")
open(os.path.join(cd, "o1_kr.out"), "w").write("SETCN rect2\n" + WID + "WIDPOINCARE return time w 1\n")
k1 = "".join(f"K1D D q 1 row 0 j {j} EXACT : coefficients meet ; x : CONTAINED\n" for j in range(12)) + "K1 q 1 row 0 EXACT : CONTAINED\n"
open(os.path.join(cd, "o1_k1.out"), "w").write(k1)
open(os.path.join(cd, "o1_k1p.out"), "w").write(k1.replace("CONTAINED", "EXCLUDED"))
open(os.path.join(cd, "o1_k2.out"), "w").write("RESULT coverplant FIRED\n")
open(os.path.join(cd, "o1_k3p.out"), "w").write("RESULT d0 nanplant REFUSED_OR_ERROR capd_proof: non-finite or inverted P jet\n")
C = R.controls(cd, rkp, rkr); check("controls all pass", [x[1] for x in C], [True] * 6)
open(os.path.join(cd, "o1_kr.out"), "w").write("SETCN rect2\n" + WID.replace("hull 1", "hull 2") + "WIDPOINCARE return time w 1\n")
open(os.path.join(cd, "o1_k1.out"), "w").write(k1.replace("CONTAINED\n", "EXCLUDED\n", 1))
C = R.controls(cd, rkp, rkr); check("K-R and K1 must FAIL", [x[1] for x in C], [True, False, False, True, True, True])

# readings: v8 = (1e11, -1e11); choose R so that rho8 is known
v8p = w("v8", "KV8 v8 1.0e11 -1.0e11 w 1 1 ; L1 2e11\nKV8 READING PASS (x)\n")
def st(rdp, rd1, rd2, done=True):
    s = "PASS set order 4 wall 3600.0 s\n"
    for r in range(2):
        for j in range(2):
            s += f"REMD q 1 row {r} j {j} R {rd1} part1 0 part2 0 trunc 0 T 0 0\nREMD q 2 row {r} j {j} R {rd2} part1 0 part2 0 trunc 0 T 0 0 0\n"
            s += f"REMDP q 1 row {r} j {j} R {rdp} part1 0 part2 0 trunc 0 T 0 0\n"
    return s + ("RESULT d0 mn DONE\n" if done else "RESULT d0 mn REFUSED_OR_ERROR sqrt\n")
# rho8 with R_D' = x, R_D = 0: radDP_x = 2e11 x -> rho = 2e11 x |vpx| / vpx^2 (+ tiny vx term) ~ 2e11 x / 3.7232e11
x_meet = 5.0e-4 * abs(R.VPX) / 2e11 * 0.5; x_miss = 5.0e-4 * abs(R.VPX) / 2e11 * 3
check("MEETS", R.reading(w("sA", st(x_meet, 1, 0)), v8p, rkr, "1e-2"), "O1 READING w 1e-2: MEETS rho8* 2.5")
check("MISSES", R.reading(w("sB", st(x_miss, 0, 0)), v8p, rkr, "1e-2"), "O1 READING w 1e-2: MISSES rho8* 1.5")
check("UNREADABLE", R.reading(w("sC", st(0, 0, 0, done=False)), v8p, rkr, "1e-2"), "O1 READING w 1e-2: UNREADABLE")
check("INVALID (K-v8 FAIL)", R.reading(w("sD", st(0, 0, 0)), w("v8f", "KV8 v8 1 1 w 1 1 ; L1 2\nKV8 READING FAIL (x)\n"), rkr, "1e-2"), "O1 READING w 1e-2: INVALID")
# projection: wall4 3600, c2 1800 -> 2.97 * 2 * 6 = 35.6 -> TAMED at w 1e-2
check("projection TAMED", R.reading(w("sE", st(0, 0, 0)), v8p, rkr, "1e-2").split("; P(w) ")[1][:10], "35.6 core-")
# the real KV8 v8 line (o1_run2.log line 12) with the KV8 READING line that followed it
REAL = "KV8 v8 1.82314066915496523372e+11 w 2.86e+05 1.21333065269017161108e+11 w 2.05e+05 w 2.8598e+05 2.0487e+05 ; L1 3.0365e+11\nKV8 READING PASS (mid of D'_8 v_8 inside D5d's VTERM 8 enclosure in both components)\n"
rp = w("v8real", REAL)
check("v2 parses the real KV8 v8 line", R.v8(rp), ((1.82314066915496523372e+11, 1.21333065269017161108e+11), "PASS"))
try: OLD.v8(rp); old_ok = True
except ValueError: old_ok = False
check("o1_read (old) FAILS on the real line", old_ok, False)
check("UNREADABLE with the real line", R.reading(w("sR", st(0, 0, 0, done=False)), rp, rkr, "1e-2"), "O1 READING w 1e-2: UNREADABLE")
print("O1 READER V2 SELFTEST " + ("PASS" if ok else "FAIL")); sys.exit(0 if ok else 1)
