"""Self-test of d2_read.py on synthetic outputs (before any D2 run). Usage: python -I d2_read_test.py"""
import os, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import d2_read as R
T = 375.63445076275184
def w(t, ex, hx): return f"WID step step 1 t {t:.6f} h 1.0e-01 hull {hx:.3e} 0 0 0 aff 0 0 0 0 exc {ex:.3e} 0 0 0 J1 w 1 mag 1\n"
cases = {"COMPLETES": w(1, 1e-4, 1e-3) + w(200, 5e-4, 1e-3) + w(T, 2e-4, 1e-3) + "WIDEND timemap steps 3\nRESULT d0 diag DONE\n",
         "FAILS": w(1, 1e-4, 1e-3) + w(50.5, 1, 2) + "RESULT d0 diag REFUSED_OR_ERROR Interval error: sqrt\n",
         "UNREADABLE": w(1, 1e-4, 1e-3)}
ok = True; d = tempfile.mkdtemp()
for want, txt in cases.items():
    fn = os.path.join(d, want); open(fn, "w").write(txt); got = R.read(fn, T)
    good = got.startswith("D2 READING " + want) and (want != "COMPLETES" or "max_t exc_x/hull_x 5.0000e-01 at t 200" in got) and (want != "FAILS" or "t_f 50.500000" in got)
    ok &= good; print(want, "ok" if good else "WRONG", "->", got)
print("D2 READER SELFTEST " + ("PASS" if ok else "FAIL"))
