"""Route 3 D0, control K4 comparison (ROUTE3_D0_PREREG.md). Every entry must INTERSECT, entry by entry. Claude Opus 5.5 (Quantum).
Both programs print an enclosure as 'mid w width' (mid to >= 20 digits; width to 2 digits, rounded); each enclosure is
rebuilt as [mid - 0.505 width, mid + 0.505 width] (the 1% inflation covers the 2-digit width rounding). K4a: r1_dev's
'D a b' and 'D2 a b c' (true derivatives) against d0_main's 'THINDER row a idx ...'. K4b: c3cmp's 'D3' value printed on
each 'D2 a b c' line, which is D3[a][b][c][0], against d0_main's 'SETDER n 3 row a idx sorted(0 b c)'."""
import os, re, sys
from decimal import Decimal, getcontext
getcontext().prec = 60
D0 = os.path.join(os.path.dirname(os.path.abspath(__file__)), "capd", "dev_out")
D = os.path.join(D0, sys.argv[1]) if len(sys.argv) > 1 else D0      # optional subdirectory of the outputs (e.g. d0v2)


def iv(mid, w): m, h = Decimal(mid), Decimal(w) * Decimal("0.505"); return m - h, m + h


def meets(a, b): return not (a[1] < b[0] or b[1] < a[0])


def d0(fn, tag):
    out = {}
    for ln in open(os.path.join(D, fn)):
        p = ln.split()
        if tag == "THINDER" and p and p[0] == "THINDER": out[(int(p[2]), p[4])] = iv(p[5], p[7])
        if tag == "SETDER" and p and p[0] == "SETDER" and p[2] == "3": out[(int(p[4]), p[6])] = iv(p[7], p[9])
    return out


def main():
    bad = 0; n = 0
    a = d0("d0_k4a_d0.out", "THINDER")
    for ln in open(os.path.join(D, "d0_k4a_r1dev.out")):
        p = ln.split()
        if p and p[0] == "D": key = (int(p[1]), p[2]); ref = iv(p[3], p[5])
        elif p and p[0] == "D2": key = (int(p[1]), "".join(sorted(p[2] + p[3]))); ref = iv(p[4], p[6])
        else: continue
        n += 1; ok = key in a and meets(a[key], ref); bad += not ok
        print("K4a %s row %d idx %s r1_dev [%.6e, %.6e] d0 %s -> %s" % (p[0], key[0], key[1], ref[0], ref[1],
              ("[%.6e, %.6e]" % a[key]) if key in a else "MISSING", "meets" if ok else "DISJOINT"))
    b = d0("d0_k4b_d0.out", "SETDER"); m = 0
    for ln in open(os.path.join(D0, "d5c_c3cmp_node1.out")):   # the committed D5c reference
        if not ln.startswith("D2 "): continue
        p = ln.split()
        if not p[1].isdigit() or "D3" not in p: continue                  # skip the summary line
        i = p.index("D3"); key = (int(p[1]), "".join(sorted("0" + p[2] + p[3]))); ref = iv(p[i + 1], p[i + 3])
        m += 1; ok = key in b and meets(b[key], ref); bad += not ok
        print("K4b D3 row %d idx %s c3cmp [%.6e, %.6e] d0 %s -> %s" % (key[0], key[1], ref[0], ref[1],
              ("[%.6e, %.6e]" % b[key]) if key in b else "MISSING", "meets" if ok else "DISJOINT"))
    print("K4 entries: K4a %d, K4b %d ; disjoint or missing %d" % (n, m, bad))
    print("K4", "PASS" if bad == 0 and n > 0 and m > 0 else "FAIL")


if __name__ == "__main__":
    main()
