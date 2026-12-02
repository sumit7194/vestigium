"""Self-test of d3_read.py on synthetic outputs (before any check-3 run). Usage: python -I d3_read_test.py"""
import os, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import d3_read as R
T = 375.63445076275184; ST = "WID start step 0 t 0.000000 h 0.000e+00 hull 1.204e-04 0.000e+00 1.979e-05 1.952e-04 aff 0 0 0 0 exc 0 0 0 0\n"
def out(hT, reach=True, start=ST):
    s = "SET0 x\n" + start + "WID step step 1 t 100.0 h 1 hull 1e-3 0 0 0 aff 0 0 0 0 exc 0 0 0 0\n"
    if reach: return s + f"WID step step 2 t {T:.6f} h 1 hull {hT:.4e} 0 0 0 aff 0 0 0 0 exc 0 0 0 0\nRESULT d0 diag TIMEMAP_DONE (x)\n"
    return s + "RESULT d0 diag REFUSED_OR_ERROR sqrt\n"
d = tempfile.mkdtemp(); fs = {}
def w(name, txt): p = os.path.join(d, name); open(p, "w").write(txt); return p
w4 = w("w4", ST)
ok = True
def check(outs, want, label):
    global ok
    _, r = R.read(w4, T, outs); got = [r[k].split(" (")[0] for k in R.NAMES[1:]]; good = got == want; ok &= good
    print(label, "ok" if good else "WRONG", got)
E0 = 1e-2 + R.G_X
check([w("a0", out(E0)), w("a1", out(5e-4 + R.G_X)), w("a2", out(3e-3 + R.G_X)), w("a3", out(8e-3 + R.G_X))], ["HELPS", "SOME", "NO HELP"], "grades")
check([w("b0", out(E0)), w("b1", out(1, reach=False)), "-", w("b3", out(9e-4 + R.G_X))], ["FAILS", "NOT AVAILABLE", "HELPS"], "fails/na/helps")
check([w("c0", out(1, reach=False)), w("c1", out(1e-3)), w("c2", out(1e-3)), w("c3", out(1e-3))], ["NO BASELINE"] * 3, "no baseline")
check([w("e0", out(E0)), w("e1", out(1e-3, start=ST.replace("1.204e-04", "1.205e-04"))), w("e2", out(1e-3)), w("e3", out(1e-3))], ["INVALID"] * 3, "kstart")
print("D3 C3 READER SELFTEST " + ("PASS" if ok else "FAIL")); sys.exit(0 if ok else 1)
