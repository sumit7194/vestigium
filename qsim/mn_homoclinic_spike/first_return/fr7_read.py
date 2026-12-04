"""Reader for the seven other beta (section 9). The decision logic is fr_read.decide (unchanged); here: per-beta headers, boxes, Tstops, P1 window, and
the exact inclusion of the fp ball and ball 0 in the cone hull box.
  fr7_read.py plant LAB OUT | box LAB TAG OUT | lab LAB DIR | all DIR      Claude Opus 5.5 (Quantum), 2026-12-03. Self-test: fr7_read_test.py"""
import os, sys
from fractions import Fraction as Fr
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import fr_read as R, fr7_prep as P


def header(o, lab): return bool(o["run"]) and f" beta {P.BETA[lab]} prec 128 order 20 tol 1.0e-24" in o["run"]


def x0(lab, fn, name):
    X = {}
    for l in open(os.path.join(R.S, "o0", lab, fn)):
        t = l.split()
        if t[0] == name and t[1] == "X0": X[int(t[2])] = R.iv(t[4], t[5])
    return X


def src(lab, tag):
    c = tag == "cone"; X = x0(lab, "cone.dump" if c else "bvp.dump", "cone_box" if c else "bvp_" + tag); s = P.sp(f"o0/{lab}/" + ("cone.spec" if c else "bvp.spec"))
    return X, Fr(float(s["Tstop"][0] if c else s["tstop"][int(tag[4:])]))


def cover(lab):
    h = x0(lab, "cone.dump", "cone_box"); ok = set(h) == {0, 1, 2, 3}
    for fn, n in (("fp.dump", "fp_ball"), ("bvp.dump", "bvp_ball0")):
        b = x0(lab, fn, n); ok = ok and set(b) == {0, 1, 2, 3} and all(h[i][0] <= b[i][0] and b[i][1] <= h[i][1] for i in (0, 2))
    return ok


def box(lab, tag, txt):
    try: o = R.parse(txt)
    except (ValueError, IndexError) as e: return "INVALID", f"unreadable: {e}"
    if not header(o, lab) or o["tag"] != tag or o["ysec"] != "0" or o["tstop"] is None or set(o["X0"]) != {0, 1, 2, 3}: return "INVALID", "header, tag, section, Tstop or X0 wrong"
    X, T = src(lab, tag)
    if set(X) != {0, 1, 2, 3}: return "INVALID", "source box not found"
    for i in range(4):
        if not (o["X0"][i][0] <= X[i][0] and X[i][1] <= o["X0"][i][1]): return "INVALID", f"X0[{i}] does not contain Option 0's"
    if o["X0"][1] != (0, 0) or o["tstop"] != T: return "INVALID", "start not on y = 0, or Tstop differs from Option 0's"
    k, info = R.decide(o)
    if k in ("UPWARD", "INDEFINITE", "INITIAL", "YEND"): return ("NOT CERTIFIED", k) if o["rc"] == 3 else ("INVALID", f"{k} but rc {o['rc']}")
    if k != "CLEAR": return "INVALID", f"{k} {info}"
    if o["rc"] != 0 or not (o["verdict"] or "").startswith(f"RESULT first_return {tag} CLEAR steps {info[0]} initial {info[1]} downward {info[2]}"): return "INVALID", "the program's own verdict disagrees"
    return "CLEAR", "steps %d initial %d downward %d" % info


def plant(lab, txt):
    try: o = R.parse(txt)
    except (ValueError, IndexError) as e: return False, f"unreadable: {e}"
    b = x0(lab, "fp.dump", "fp_ball"); lo, hi = P.rt_fp(lab); ts = Fr(float(P.sp(f"o0/{lab}/fp.spec")["Tstop"][0]))
    if not header(o, lab) or o["tag"] != "p1" or o["ysec"] != "0" or set(o["X0"]) != {0, 1, 2, 3}: return False, "header, tag, section or X0 wrong"
    if not all(o["X0"][i][0] <= b[i][0] and b[i][1] <= o["X0"][i][1] for i in range(4)): return False, "X0 does not contain the fp ball"
    if o["tstop"] is None or not o["tstop"] > hi + 2: return False, "the window does not contain the certified crossing"
    k, info = R.decide(o)
    if k not in ("UPWARD", "INDEFINITE"): return False, f"read {k}, expected UPWARD or INDEFINITE"
    if o["rc"] != 3 or not (o["verdict"] or "").startswith(f"REFUSED {k} step {info['k']} "): return False, "the program's own verdict disagrees"
    if info["nd"] < 1: return False, "no downward step before the refusal"
    if info["t0"][0] > hi + 2 or info["t1"][1] < ts: return False, f"refused at t {float(info['t0'][0]):.3f}, outside [Tstop_fp, rt_fp + 2]"
    return True, f"refused {k} at step {info['k']}, t {float(info['t0'][0]):.4f} to {float(info['t1'][1]):.4f}, after {info['nd']} downward step(s); rt_fp {float(lo):.4f}"


def lab_reading(lab, d):
    rd = lambda n: open(os.path.join(d, lab, n + ".out")).read()
    try: pl, why = plant(lab, rd("p1"))
    except OSError: pl, why = False, "missing"
    print(f"FR7 {lab} PLANT p1: {'REFUSED AS NAMED' if pl else 'INVALID'} ({why})"); cv = cover(lab); print(f"FR7 {lab} COVER fp ball and ball 0 inside the cone hull box: {cv}"); ks = []
    for t in R.TAGS:
        try: k, w = box(lab, t, rd(t))
        except OSError: k, w = "INVALID", "missing"
        ks.append(k); print(f"FR7 {lab} BOX {t}: {k} ({w})")
    r = "INVALID" if "INVALID" in ks or not pl or not cv else ("PASS" if all(k == "CLEAR" for k in ks) else "NOT CERTIFIED")
    print(f"FR7 {lab} beta {P.BETA[lab]} READING {r} (boxes CLEAR {ks.count('CLEAR')}/9, plant {'PASS' if pl else 'INVALID'}, cover {cv})"); return r


def main(a):
    if a[0] == "plant": ok, w = plant(a[1], open(a[2]).read()); print(f"FR7 {a[1]} PLANT p1: {'REFUSED AS NAMED' if ok else 'INVALID'} ({w})"); return 0 if ok else 1
    if a[0] == "box": k, w = box(a[1], a[2], open(a[3]).read()); print(f"FR7 {a[1]} BOX {a[2]}: {k} ({w})"); return 0 if k == "CLEAR" else 1
    if a[0] == "lab": return 0 if lab_reading(a[1], a[2]) == "PASS" else 1
    rs = [lab_reading(l, a[1]) for l in P.BETA]; ok = all(r == "PASS" for r in rs); print(f"FR7 ALL: PASS {rs.count('PASS')}/7, {'ALL PASS' if ok else 'NOT ALL PASS'}"); return 0 if ok else 1


if __name__ == "__main__": sys.exit(main(sys.argv[1:]))
