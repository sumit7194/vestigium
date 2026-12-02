"""Self-test of d2w4_read.py on synthetic outputs (written before the W4 run). Usage: python -I d2w4_read_test.py"""
import os, sys, math, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import d2w4_read as R
T = 375.63445076275184
def w(t, ex, hx): return f"WID step step 1 t {t:.6f} h 1.0e-01 hull {hx:.3e} 0 0 0 aff 0 0 0 0 exc {ex:.3e} 0 0 0 J1 w 1 mag 1\n"
def series(tx, tf, rate=0.06, done=False):
    s = ""; t = 0.0
    while t <= (T if done else tf) + 1e-9:
        e = 0.1 * math.exp(rate * (t - tx)); s += w(t, e, e + 1e-4); t = round(t + 1.0, 6)
        if done and t > T: break
    if done: return s + w(T, 1e-3, 2e-3) + "WIDEND timemap\nRESULT d0 diag DONE\n"
    return s + w(tf, 5.0, 5.0) + "RESULT d0 diag REFUSED_OR_ERROR Interval error: sqrt\n"
cases = [("HOLDS", series(190, 212), "LAW HOLDS"), ("LATE", series(240, 262), "LAW FAILS-LATE (t_f 262"),
         ("COMPLETES", series(500, 0, done=True), "LAW FAILS-LATE (COMPLETES)"), ("EARLY", series(160, 180), "LAW FAILS-EARLY (t_f 180"),
         ("SPLIT", series(160, 200), "LAW SPLIT (t_f 200.000 in [185, 250] but t_x 160.000"),
         ("EDGE", series(170, 185), "LAW HOLDS (t_f 185.000"), ("UNREADABLE", w(1, 1e-4, 1e-3), "LAW UNREADABLE")]
ok = True; d = tempfile.mkdtemp()
for name, txt, want in cases:
    fn = os.path.join(d, name); open(fn, "w").write(txt); base, tx, law, win = R.read(fn, T)
    good = law.startswith(want)
    if name == "HOLDS":   # slope 0.06 by construction in every window below t_x
        good &= len(win) == 4 and all("slope 0.0600" in x for x in win)
    ok &= good; print(name, "ok" if good else "WRONG", "->", law, "|", "; ".join(win))
print("D2-W4 READER SELFTEST " + ("PASS" if ok else "FAIL"))
