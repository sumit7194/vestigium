"""Specs and provenance table for the seven other beta (FIRST_RETURN_PREREG.md section 9). Reads o0/LABEL only; writes specs7/LABEL/*.spec and
prints the table. Usage: python -I fr7_prep.py"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); S = os.path.dirname(HERE); sys.path.insert(0, HERE)
import fr_read as R
BETA = {"p1e-3": "1/1000", "m1e-3": "-1/1000", "p3e-3": "3/1000", "m3e-3": "-3/1000", "p1e-2": "1/100", "m1e-2": "-1/100", "m3e-2": "-3/100"}


def sp(fn): return {l.split()[0]: l.split()[1:] for l in open(os.path.join(S, fn)) if l.strip()}
def grab(rx, fn): return re.search(rx, open(os.path.join(S, fn)).read(), re.M)[1]


def rt_fp(lab):
    for l in open(os.path.join(S, "o0", lab, "fp.dump")):
        t = l.split()
        if t[0] == "fp_ball" and t[1] == "rt": return R.iv(t[4], t[5])
    raise ValueError("no fp_ball rt in " + lab)


def main():
    for lab, be in BETA.items():
        d = f"o0/{lab}/"; fp, cone, bvp = sp(d + "fp.spec"), sp(d + "cone.spec"), sp(d + "bvp.spec")
        assert fp["beta"] == cone["beta"] == bvp["beta"] == [be] and bvp["m"] == ["9"] and fp["prec"] == ["128"] and fp["order"] == ["20"] and fp["tol"] == ["1e-24"]
        rb, rf = grab(r"^BALL r (\S+)", d + "bvp.out"), grab(r"^RESULT fp CERTIFIED rho (\S+)", d + "fp.out")
        assert grab(r"^RESULT bvp krawczyk (\S+)", d + "bvp.out") == "CERTIFIED" and grab(r"^RESULT cone (\S+)", d + "cone.out") == "CERTIFIED"
        lo, hi = rt_fp(lab); tp = float(lo) + float(fp["Tstop"][0]); o = os.path.join(HERE, "specs7", lab); os.makedirs(o, exist_ok=True)
        def w(n, t): open(os.path.join(o, n + ".spec"), "w").write(f"beta {be}\nprec 128\norder 20\ntol 1e-24\ntag {n}\nysec 0\n" + t)
        w("p1", f"Tstop {tp!r}\nz {' '.join(fp['w'])}\nr {rf}\n")
        w("cone", f"Tstop {cone['Tstop'][0]}\nc {' '.join(cone['c'])}\nT {' '.join(cone['T'])}\ndelta {cone['delta'][0]}\n")
        for i in range(1, 9): w(f"ball{i}", f"Tstop {bvp['tstop'][i]}\nz {bvp['z'][2*i-2]} {bvp['z'][2*i-1]}\nr {rb}\n")
        print(f"PROV {lab} beta {be} | fp rt [{float(lo):.14f}] from {d}fp.dump (fp_ball rt) | fp Tstop {fp['Tstop'][0]} from {d}fp.spec (RESULT fp CERTIFIED, r {rf}) | P1 Tstop {tp!r} = rt + Tstop"
              f" | cone Tstop {cone['Tstop'][0]}, delta {cone['delta'][0]} from {d}cone.spec | node Tstops 1..8 {' '.join(bvp['tstop'][1:])} from {d}bvp.spec | r {rb} from {d}bvp.out")


if __name__ == "__main__": main()
