"""First-return check reader (FIRST_RETURN_PREREG.md). Re-decides every clause from the printed hex endpoints (exact rationals); it does
not use the program's own verdict except to require that it agrees.
  fr_read.py plants P1.out P2.out          -> FR PLANTS PASS | FR PLANTS INVALID ...
  fr_read.py box TAG OUT                   -> FR BOX TAG CLEAR | NOT CERTIFIED | INVALID ...
  fr_read.py all DIR                       -> one line per box + FR READING PASS | NOT CERTIFIED | INVALID
TAG in cone, ball1..ball8.  Claude Opus 5.5 (Quantum), 2026-12-03. Self-test: fr_read_test.py"""
import os, re, sys
from fractions import Fraction as Fr
HERE = os.path.dirname(os.path.abspath(__file__)); S = os.path.dirname(HERE)
TAGS = ["cone"] + [f"ball{i}" for i in range(1, 9)]
WIN = {"p1": (Fr("106.8"), Fr("110.9")), "p2": (Fr(80), Fr(84))}
HEXRE = re.compile(r"([-+]?)0x([0-9a-fA-F]*)\.?([0-9a-fA-F]*)p([-+]?\d+)")


def hx(s):
    m = HEXRE.fullmatch(s)
    if not m: raise ValueError("not a finite hex number: " + s)
    v = Fr(int((m[2] + m[3]) or "0", 16)) * Fr(2) ** (int(m[4]) - 4 * len(m[3])); return -v if m[1] == "-" else v


def iv(a, b):
    lo, hi = hx(a), hx(b)
    if lo > hi: raise ValueError("inverted interval")
    return lo, hi


def parse(txt):
    o = dict(X0={}, steps=[], yend=None, tstop=None, tag=None, ysec=None, run=None, rc=None, verdict=None)
    for l in txt.splitlines():
        t = l.split()
        if not t: continue
        if t[0] == "RUN": o["run"] = l
        elif t[0] == "BOX": o["tag"], o["ysec"] = t[1], t[3]
        elif t[0] == "X0": o["X0"][int(t[1])] = iv(t[2], t[3])
        elif t[0] == "TSTOP": o["tstop"] = hx(t[1])
        elif t[0] == "STEP":
            if t[2] != "t0" or t[5] != "t1" or t[8] != "y": raise ValueError("bad STEP line")
            o["steps"].append(dict(k=int(t[1]), t0=iv(t[3], t[4]), t1=iv(t[6], t[7]), y=iv(t[9], t[10]), yd=iv(t[12], t[13]) if len(t) > 11 and t[11] == "ydot" else None))
        elif t[0] == "END": o["yend"] = iv(t[2], t[3])
        elif t[0] in ("REFUSED", "INVALID", "ERROR", "RESULT"): o["verdict"] = l
        elif t[0] == "RC": o["rc"] = int(t[1])
    return o


def decide(o):
    """(kind, info) from the step lines alone. kind: CLEAR, INITIAL, UPWARD, INDEFINITE, NODOWN, YEND, GAP, BAD"""
    st = o["steps"]; planted = Fr(o["ysec"]) != 0
    if not st: return "BAD", "no steps"
    if st[0]["t0"] != (0, 0): return "GAP", "the first step does not start at t = 0"
    for i, s in enumerate(st):
        if s["k"] != i + 1: return "GAP", f"step number {s['k']} at place {i + 1}"
        if s["t1"][1] <= s["t0"][0]: return "GAP", f"step {s['k']} does not advance"
        if i and (s["t0"][0] > st[i-1]["t1"][1] or s["t0"][1] < st[i-1]["t1"][0]): return "GAP", f"t gap before step {s['k']}"
    initial, ni, nd = not planted, 0, 0
    for s in st:
        y = s["y"]; touch = not (y[0] > 0 or y[1] < 0)
        if touch and s["yd"] is None: return "BAD", f"step {s['k']} touches but has no ydot"
        if initial:
            if touch:
                ni += 1
                if not s["yd"][0] > 0: return "INITIAL", s
            else:
                if ni == 0 or not y[0] > 0: return "INITIAL", s
                initial = False
        elif touch:
            if not s["yd"][1] < 0: return ("UPWARD" if s["yd"][0] > 0 else "INDEFINITE"), dict(s, nd=nd)
            nd += 1
    if initial: return "INITIAL", "the initial group never ended"
    if nd < 1: return "NODOWN", nd
    if o["yend"] is None or not o["yend"][1] < 0: return "YEND", o["yend"]
    last = st[-1]["t1"]
    if not (last[0] <= o["tstop"] <= last[1]): return "GAP", "the last step does not end at Tstop"
    return "CLEAR", (len(st), ni, nd)


def s2(tag):
    """S2's start box (exact, v4 dump) and Tstop (the spec string read as S2's program reads it, std::stod = float)"""
    name = "cone_box" if tag == "cone" else "bvp_" + tag; fn = "cone.dump" if tag == "cone" else "bvp.dump"; X = {}
    for l in open(os.path.join(S, "s2v4", "mn", fn)):
        t = l.split()
        if t[0] == name and t[1] == "X0": X[int(t[2])] = iv(t[4], t[5])
    sp = {l.split()[0]: l.split()[1:] for l in open(os.path.join(S, "s2", "mn", "cone.spec" if tag == "cone" else "bvp.spec")) if l.strip()}
    return X, Fr(float(sp["Tstop"][0] if tag == "cone" else sp["tstop"][int(tag[4:])]))


def header(o): return bool(o["run"]) and " beta 3/100 prec 128 order 20 tol 1.0e-24" in o["run"]


def box(tag, txt):
    try: o = parse(txt)
    except (ValueError, IndexError) as e: return "INVALID", f"unreadable: {e}"
    if not header(o) or o["tag"] != tag or o["ysec"] != "0" or o["tstop"] is None or set(o["X0"]) != {0, 1, 2, 3}: return "INVALID", "header, tag, section, Tstop or X0 wrong"
    X, T = s2(tag)
    if set(X) != {0, 1, 2, 3}: return "INVALID", "S2 box not found"
    for i in range(4):
        if not (o["X0"][i][0] <= X[i][0] and X[i][1] <= o["X0"][i][1]): return "INVALID", f"X0[{i}] does not contain S2's"
    if o["X0"][1] != (0, 0): return "INVALID", "start not on y = 0"
    if o["tstop"] != T: return "INVALID", "Tstop differs from S2's"
    k, info = decide(o)
    if k in ("UPWARD", "INDEFINITE", "INITIAL", "YEND"):
        if o["rc"] != 3: return "INVALID", f"{k} but rc {o['rc']}"
        return "NOT CERTIFIED", k
    if k != "CLEAR": return "INVALID", f"{k} {info}"
    if o["rc"] != 0 or not (o["verdict"] or "").startswith(f"RESULT first_return {tag} CLEAR steps {info[0]} initial {info[1]} downward {info[2]}"): return "INVALID", "the program's own verdict disagrees"
    return "CLEAR", "steps %d initial %d downward %d" % info


def plant(tag, txt):
    try: o = parse(txt)
    except (ValueError, IndexError) as e: return False, f"unreadable: {e}"
    if not header(o) or o["tag"] != tag or o["ysec"] != ("0" if tag == "p1" else "-1/2"): return False, "header, tag or section wrong"
    k, info = decide(o)
    if k not in ("UPWARD", "INDEFINITE"): return False, f"read {k}, expected UPWARD or INDEFINITE"
    if o["rc"] != 3 or not (o["verdict"] or "").startswith(f"REFUSED {k} step {info['k']} "): return False, "the program's own verdict disagrees"
    if info["nd"] < 1: return False, "no downward step before the refusal"
    lo, hi = WIN[tag]
    if info["t0"][0] > hi or info["t1"][1] < lo: return False, f"refused at t {float(info['t0'][0]):.3f}, outside [{float(lo)}, {float(hi)}]"
    return True, f"refused {k} at step {info['k']}, t {float(info['t0'][0]):.4f} to {float(info['t1'][1]):.4f}, after {info['nd']} downward step(s)"


def main(a):
    if a[0] == "plants":
        R = [plant(t, open(f).read()) for t, f in zip(("p1", "p2"), a[1:3])]
        for t, (ok, why) in zip(("p1", "p2"), R): print(f"FR PLANT {t}: {'REFUSED AS NAMED' if ok else 'INVALID'} ({why})")
        ok = len(R) == 2 and all(r[0] for r in R); print("FR PLANTS", "PASS" if ok else "INVALID"); return 0 if ok else 1
    if a[0] == "box":
        k, w = box(a[1], open(a[2]).read()); print(f"FR BOX {a[1]}: {k} ({w})"); return 0 if k == "CLEAR" else 1
    ks = []
    for t in TAGS:
        fn = os.path.join(a[1], t + ".out"); k, w = box(t, open(fn).read()) if os.path.isfile(fn) else ("INVALID", "missing")
        ks.append(k); print(f"FR BOX {t}: {k} ({w})")
    try: pl = all(plant(t, open(os.path.join(a[1], t + ".out")).read())[0] for t in ("p1", "p2"))
    except OSError: pl = False
    r = "INVALID" if ("INVALID" in ks or not pl) else ("PASS" if all(k == "CLEAR" for k in ks) else "NOT CERTIFIED")
    print(f"FR READING {r} (boxes CLEAR {ks.count('CLEAR')}/9, plants {'PASS' if pl else 'INVALID'})"); return 0 if r == "PASS" else 1


if __name__ == "__main__": sys.exit(main(sys.argv[1:]))
