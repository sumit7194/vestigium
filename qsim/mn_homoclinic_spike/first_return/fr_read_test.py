"""Self-test of fr_read.py on synthetic outputs (written before any run). Usage: python -I fr_read_test.py"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import fr_read as R
from fractions import Fraction as Fr


def h(v):   # exact hex of a dyadic rational
    v = Fr(v); n, d = v.numerator, v.denominator; e = d.bit_length() - 1; assert d == 1 << e; return f"{'-' if n < 0 else ''}0x{abs(n):x}p-{e}"


def mk(tag, ysec, tstop, X, rows, end, verdict, rc):
    o = ["RUN first_return spec s beta 3/100 prec 128 order 20 tol 1.0e-24", f"BOX {tag} ysec {ysec}"]
    o += [f"X0 {i} {h(X[i][0])} {h(X[i][1])}" for i in range(4)] + [f"TSTOP {h(tstop)}"]
    for k, (a, b, y0, y1, yd) in enumerate(rows, 1):
        o.append(f"STEP {k} t0 {h(a)} {h(a)} t1 {h(b)} {h(b)} y {h(y0)} {h(y1)}" + (f" ydot {h(yd[0])} {h(yd[1])} TOUCH" if yd else ""))
    if end: o.append(f"END y {h(end[0])} {h(end[1])}")
    return "\n".join(o + [verdict, f"RC {rc} total wall 1 s"]) + "\n"


X, T = R.s2("ball3"); q = Fr(1, 4); U, D = (q, 2*q), (-2*q, -q)
def rows(last, mid=None, dn=D): return [(0, 1, 0, q, U), (1, 2, q, 2*q, None), (2, 3, -q, q, dn)] + (mid or []) + [(3, last, -2*q, -q, None)]
OKV = "RESULT first_return ball3 CLEAR steps 4 initial 1 downward 1"
def b(**k):
    a = dict(tag="ball3", ysec="0", tstop=T, X=X, rows=rows(T), end=(-q, -q/2), verdict=OKV, rc=0); a.update(k); return mk(**a)
C = []
C.append(("good", R.box("ball3", b())[0], "CLEAR"))
C.append(("downward ydot sign flipped", R.box("ball3", b(rows=rows(T, dn=U), verdict="REFUSED UPWARD step 3 : x", rc=3))[0], "NOT CERTIFIED"))
C.append(("flipped but program says CLEAR", R.box("ball3", b(rows=rows(T, dn=U)))[0], "INVALID"))
C.append(("indefinite ydot", R.box("ball3", b(rows=rows(T, dn=(-q, q)), verdict="REFUSED INDEFINITE step 3 : x", rc=3))[0], "NOT CERTIFIED"))
nd = [(0, 1, 0, q, U), (1, 2, q, 2*q, None), (2, T, -2*q, -q, None)]
C.append(("downward group deleted", R.box("ball3", b(rows=nd, verdict="RESULT first_return ball3 CLEAR steps 3 initial 1 downward 0"))[0], "INVALID"))
C.append(("step deleted (t gap)", R.box("ball3", b(rows=[rows(T)[0], rows(T)[2], rows(T)[3]]))[0], "INVALID"))
C.append(("last step short of Tstop", R.box("ball3", b(rows=rows(50)))[0], "INVALID"))
C.append(("first step not at 0", R.box("ball3", b(rows=[(Fr(1, 2), 1, 0, q, U)] + rows(T)[1:]))[0], "INVALID"))
sh = {i: X[i] for i in X}; w = X[0][1] - X[0][0]; sh[0] = (X[0][0] + w / 8, X[0][1])
C.append(("box shrunk below S2's", R.box("ball3", b(X=sh))[0], "INVALID"))
C.append(("Tstop altered", R.box("ball3", b(tstop=T + q, rows=rows(T + q)))[0], "INVALID"))
C.append(("NaN", R.box("ball3", b().replace(h(-q), "nan", 1))[0], "INVALID"))
C.append(("touching step without ydot", R.box("ball3", b(rows=rows(T, mid=None)[:2] + [(2, 3, -q, q, None)] + rows(T)[3:]))[0], "INVALID"))
C.append(("initial ydot not > 0", R.box("ball3", b(rows=[(0, 1, 0, q, (-q, q))] + rows(T)[1:], verdict="REFUSED INITIAL step 1 : x", rc=3))[0], "NOT CERTIFIED"))
C.append(("y(Tstop) not < 0", R.box("ball3", b(end=(-q, q), verdict="REFUSED YEND : x", rc=3))[0], "NOT CERTIFIED"))
C.append(("wrong beta", R.box("ball3", b().replace("3/100", "1/100"))[0], "INVALID"))
C.append(("planted section in a target", R.box("ball3", b(ysec="-1/2"))[0], "INVALID"))
X0 = {i: (Fr(0), Fr(0)) for i in range(4)}
def p(tag, t, yd, kind, verdict=None, rc=3, down=True, ysec=None):
    r = [(0, 1, 0, q, U), (1, 2, q, 2*q, None), (2, t, -q, q, D) if down else (2, t, q, 2*q, None), (t, t + 1, -q, q, yd)]
    return mk(tag, ysec or ("0" if tag == "p1" else "-1/2"), Fr(200), X0, r if tag == "p1" else [(0, 2, q, 2*q, None)] + [(2, t, -q, q, D) if down else (2, t, q, 2*q, None), (t, t+1, -q, q, yd)], None,
              verdict or f"REFUSED {kind} step {4 if tag == 'p1' else 3} : x", rc)
C.append(("p1 named", R.plant("p1", p("p1", 108, U, "UPWARD"))[0], True))
C.append(("p2 named (indefinite)", R.plant("p2", p("p2", 82, (-q, q), "INDEFINITE"))[0], True))
C.append(("p1 refused at the wrong time", R.plant("p1", p("p1", 60, U, "UPWARD"))[0], False))
C.append(("p1 not refused", R.plant("p1", p("p1", 108, D, "UPWARD", verdict="RESULT first_return p1 CLEAR steps 4 initial 1 downward 2", rc=0))[0], False))
C.append(("p1 refused, no downward step before", R.plant("p1", p("p1", 108, U, "UPWARD", down=False))[0], False))
C.append(("p2 without the planted section", R.plant("p2", p("p2", 82, U, "UPWARD", ysec="0"))[0], False))
for n, g, want in C: print(n, "->", g, "ok" if g == want else "WRONG")
ok = all(g == want for _, g, want in C); print("FR READER SELFTEST", "PASS" if ok else "FAIL", f"({len(C)} cases)"); sys.exit(0 if ok else 1)
