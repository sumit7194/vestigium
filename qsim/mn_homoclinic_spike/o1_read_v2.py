"""o1_read_v2.py = o1_read.py with ONE change, in v8(): the second component of v_8 is read from token 5 of the real
"KV8 v8" line (token 3 is the width marker "w"; o1_read.py crashed on it at the end of Stage A, 2026-12-04 12:17:44).
Nothing else differs: readings, bar, projection and rules as registered. Committed while B2 runs, before B2 ends;
o1_read.py and the running harness are untouched. Self-test: o1_read_v2_test.py.

Original docstring follows.
Route 3 option 1 (ROUTE3_D0_PREREG.md, amendment O1): the readings, fixed BEFORE any O1 run.
Claude Opus 5.5 (Quantum), 2026-12-02. DIAGNOSTIC / MEASUREMENT ONLY.
  controls DIR                      -> one line per control (PASS/FAIL) and "O1 CONTROLS PASS|FAIL"
  stage STAGE_OUT V8_OUT KR_OUT W   -> "O1 READING w W: MEETS|MISSES|UNREADABLE ..." (+ projection when MEETS)
rho8 = [radDP_x |v_px| + radDP_p |v_x| + |a_x| radV_p + |a_p| radV_x] / v_px^2, radDP_r = sum_j R_D'[r][j] |v8_j|,
radV_r = sum_j R_D[r][j] |v8_j|; rho8* = min over the D degree (1, 2) with D' at degree 1; MEETS iff rho8* <= 5.0e-4.
Projection (MEETS only) P(w) = 2.97 h x c8(4)/c8(2) x (0.06/w): c8(4) = the stage's set-order-4 wall, c8(2) = K-R's
order-2 pass wall (INFERRED proxy); TAMED <= 120, PARTIAL 120-1200, BLOCKED > 1200 core-h."""
import sys, os, re

VX, VPX = 1.868157064028108, -3.723157579608754e11          # D5d V line mids
AX, AP = 3.841036799480788e10, 1.044571581292076e11          # D5d VTERM 8 mids
BAR = 5.0e-4


def lines(fn, pre):
    return [l.rstrip("\n") for l in open(fn) if l.startswith(pre)] if os.path.isfile(fn) else None


def same(new, old, pres):
    a = [l for l in (lines(new, "") or []) if l.startswith(pres)]
    b = [l for l in (lines(old, "") or []) if l.startswith(pres)]
    return (len(a) > 0 and a == b), len(a), len(b)


def controls(d, ref_kp, ref_kr):
    out = []
    ok, na, nb = same(os.path.join(d, "o1_kp.out"), ref_kp, ("WID ", "WIDEND"))
    out.append(("K-P", ok, f"WID/WIDEND lines {na} vs committed {nb}, identical {ok}"))
    ok, na, nb = same(os.path.join(d, "o1_kr.out"), ref_kr, ("WID ", "WIDEND", "WIDPOINCARE"))
    out.append(("K-R", ok, f"WID/WIDEND/WIDPOINCARE lines {na} vs committed {nb}, identical {ok}"))
    for name, fn, want, pre in (("K1", "o1_k1.out", "CONTAINED", ("K1 ", "K1D ")), ("K1p", "o1_k1p.out", "EXCLUDED", ("K1 ", "K1D "))):
        L = [l for l in (lines(os.path.join(d, fn), "") or []) if l.startswith(pre)]
        nk1d = sum(1 for l in L if l.startswith("K1D "))
        ok = len(L) > 0 and nk1d >= 12 and all(l.rstrip().endswith(": " + want) for l in L)
        out.append((name, ok, f"{len(L)} lines ({nk1d} K1D), all {want}: {ok}"))
    L = lines(os.path.join(d, "o1_k2.out"), "RESULT") or []
    ok = any("coverplant FIRED" in l for l in L); out.append(("K2", ok, f"coverplant FIRED: {ok}"))
    L = lines(os.path.join(d, "o1_k3p.out"), "RESULT") or []
    ok = any("REFUSED_OR_ERROR" in l and "non-finite" in l for l in L); out.append(("K3p", ok, f"nanplant REFUSED (non-finite): {ok}"))
    return out


def v8(fn):
    L = lines(fn, "KV8") or []
    rd = [l for l in L if l.startswith("KV8 READING")]
    vl = [l for l in L if l.startswith("KV8 v8 ")]
    if not rd or not vl: return None, None
    t = vl[0].split()
    # d0_main prints "KV8 v8 V0 w W0 V1 w W1 w ...": V1 is token 5. o1_read.py took token 3 ("w") and crashed (2026-12-04).
    v = (float(t[2]), float(t[5] if t[3] == "w" else t[3]))
    return v, rd[0].split()[2]


def stage(fn):
    res = lines(fn, "RESULT") or []; R = {}; wall4 = None
    for l in lines(fn, "") or []:
        t = l.split()
        if t[:1] in (["REMD"], ["REMDP"]):
            R[(t[0], int(t[2]), int(t[4]), int(t[6]))] = float(t[8])
        m = re.match(r"PASS set order 4 wall ([0-9.]+) s", l)
        if m: wall4 = float(m.group(1))
    done = any(l.startswith("RESULT d0 mn DONE") for l in res)
    return done, R, wall4, (res[-1] if res else None)


def rho8(R, v, qd):
    try:
        rDP = [sum(R[("REMDP", 1, r, j)] * abs(v[j]) for j in range(2)) for r in range(2)]
        rV = [sum(R[("REMD", qd, r, j)] * abs(v[j]) for j in range(2)) for r in range(2)]
    except KeyError:
        return None
    return (rDP[0] * abs(VPX) + rDP[1] * abs(VX) + abs(AX) * rV[1] + abs(AP) * rV[0]) / VPX ** 2


def kr_wall(fn):
    for l in lines(fn, "PASS diag set order 2 wall") or []:
        return float(l.split()[6])
    return None


def reading(stage_out, v8_out, kr_out, w):
    v, kv = v8(v8_out)
    if v is None or kv != "PASS": return f"O1 READING w {w}: INVALID (K-v8 {'missing' if v is None else kv})"
    done, R, wall4, last = stage(stage_out)
    if not done: return f"O1 READING w {w}: UNREADABLE (stage did not finish: {last})"
    rs = {qd: rho8(R, v, qd) for qd in (1, 2)}; rs = {k: x for k, x in rs.items() if x is not None}
    if not rs: return f"O1 READING w {w}: UNREADABLE (REMD/REMDP lines missing)"
    qbest = min(rs, key=rs.get); r = rs[qbest]
    detail = "; ".join(f"rho8(D deg {k}) {x:.4e}" for k, x in sorted(rs.items())) + f"; v8 {v[0]:.4e} {v[1]:.4e}"
    if r > BAR: return f"O1 READING w {w}: MISSES rho8* {r:.4e} = {r / BAR:.3g} x the bar ({detail})"
    c2 = kr_wall(kr_out); wv = float(w)
    if wall4 is None or c2 is None: proj = "projection n/a (a pass wall is missing)"
    else:
        P = 2.97 * (wall4 / c2) * (0.06 / wv)
        band = "TAMED" if P <= 120 else ("PARTIAL" if P <= 1200 else "BLOCKED")
        proj = f"P(w) {P:.1f} core-h ({band}; c8(4) {wall4:.0f} s, c8(2) {c2:.0f} s INFERRED proxy)"
    return f"O1 READING w {w}: MEETS rho8* {r:.4e} <= {BAR:g} ({detail}); {proj}"


if __name__ == "__main__":
    if sys.argv[1] == "controls":
        d, rkp, rkr = sys.argv[2:5]; C = controls(d, rkp, rkr)
        for n, ok, why in C: print(f"O1 CONTROL {n}: {'PASS' if ok else 'FAIL'} ({why})")
        print("O1 CONTROLS " + ("PASS" if all(ok for _, ok, _ in C) else "FAIL"))
    else:
        print(reading(*sys.argv[2:6]))
