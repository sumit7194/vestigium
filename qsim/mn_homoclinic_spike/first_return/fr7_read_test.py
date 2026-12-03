"""Self-test of fr7_read.py on synthetic outputs (written before any run at the seven beta). Usage: python -I fr7_read_test.py"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import fr_read as R, fr7_read as Q, fr7_prep as P
from fractions import Fraction as Fr


def h(v):
    v = Fr(v); n, d = v.numerator, v.denominator; e = d.bit_length() - 1; assert d == 1 << e; return f"{'-' if n < 0 else ''}0x{abs(n):x}p-{e}"


def mk(be, tag, tstop, X, rows, end, verdict, rc):
    o = [f"RUN first_return spec s beta {be} prec 128 order 20 tol 1.0e-24", f"BOX {tag} ysec 0"] + [f"X0 {i} {h(X[i][0])} {h(X[i][1])}" for i in range(4)] + [f"TSTOP {h(tstop)}"]
    for k, (a, b, y0, y1, yd) in enumerate(rows, 1):
        o.append(f"STEP {k} t0 {h(a)} {h(a)} t1 {h(b)} {h(b)} y {h(y0)} {h(y1)}" + (f" ydot {h(yd[0])} {h(yd[1])} TOUCH" if yd else ""))
    if end: o.append(f"END y {h(end[0])} {h(end[1])}")
    return "\n".join(o + [verdict, f"RC {rc} total wall 1 s"]) + "\n"


q = Fr(1, 4); U, D = (q, 2*q), (-2*q, -q); C = []
for lab, be in P.BETA.items():
    C.append((lab + " cover", Q.cover(lab), True))
    for tag in ("cone", "ball5"):
        X, T = Q.src(lab, tag); rows = [(0, 1, 0, q, U), (1, 2, q, 2*q, None), (2, 3, -q, q, D), (3, T, -2*q, -q, None)]; ok = f"RESULT first_return {tag} CLEAR steps 4 initial 1 downward 1"
        good = mk(be, tag, T, X, rows, (-q, -q/2), ok, 0)
        C.append((f"{lab} {tag} good", Q.box(lab, tag, good)[0], "CLEAR"))
        other = next(b for b in P.BETA.values() if b != be); C.append((f"{lab} {tag} wrong beta", Q.box(lab, tag, good.replace(f"beta {be} ", f"beta {other} "))[0], "INVALID"))
        C.append((f"{lab} {tag} Tstop altered", Q.box(lab, tag, mk(be, tag, T + q, X, rows[:3] + [(3, T + q, -2*q, -q, None)], (-q, -q/2), ok, 0))[0], "INVALID"))
        sh = dict(X); w = X[0][1] - X[0][0]; sh[0] = (X[0][0] + w/8, X[0][1]); C.append((f"{lab} {tag} box shrunk", Q.box(lab, tag, mk(be, tag, T, sh, rows, (-q, -q/2), ok, 0))[0], "INVALID"))
        up = rows[:2] + [(2, 3, -q, q, U)] + rows[3:]; C.append((f"{lab} {tag} upward", Q.box(lab, tag, mk(be, tag, T, X, up, (-q, -q/2), "REFUSED UPWARD step 3 : x", 3))[0], "NOT CERTIFIED"))
        C.append((f"{lab} {tag} upward but CLEAR claimed", Q.box(lab, tag, mk(be, tag, T, X, up, (-q, -q/2), ok, 0))[0], "INVALID"))
        C.append((f"{lab} {tag} gap", Q.box(lab, tag, mk(be, tag, T, X, [rows[0], rows[2], rows[3]], (-q, -q/2), ok, 0))[0], "INVALID"))
    b = Q.x0(lab, "fp.dump", "fp_ball"); lo, hi = P.rt_fp(lab); t = int(lo); ts = Fr(int(2*lo))
    def p(t0=t, yd=U, kind="UPWARD", down=True, X=b, T=ts, v=None, rc=3):
        r = [(0, 1, 0, q, U), (1, 2, q, 2*q, None), (2, t0, -q, q, D) if down else (2, t0, q, 2*q, None), (t0, t0+1, -q, q, yd)]
        return mk(be, "p1", T, X, r, None, v or f"REFUSED {kind} step 4 : x", rc)
    C.append((lab + " p1 named", Q.plant(lab, p())[0], True)); C.append((lab + " p1 indefinite", Q.plant(lab, p(yd=(-q, q), kind="INDEFINITE"))[0], True))
    C.append((lab + " p1 wrong time", Q.plant(lab, p(t0=60))[0], False)); C.append((lab + " p1 not refused", Q.plant(lab, p(yd=D, v="RESULT first_return p1 CLEAR steps 4 initial 1 downward 2", rc=0))[0], False))
    C.append((lab + " p1 no downward", Q.plant(lab, p(down=False))[0], False)); C.append((lab + " p1 short window", Q.plant(lab, p(T=Fr(int(lo))))[0], False))
bad = [c for c in C if c[1] != c[2]]
for c in bad: print("WRONG", c)
print("FR7 READER SELFTEST", "PASS" if not bad else "FAIL", f"({len(C)} cases)"); sys.exit(0 if not bad else 1)
