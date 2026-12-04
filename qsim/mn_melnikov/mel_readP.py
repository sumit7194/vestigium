"""mel_readP.py -- the reader of PREREG_PRINTED_LEVEL.md, fixed before any run. Decisions only from the JSON files; Arb on their printed balls.
  p1 OUT            -> P1 REFUSED AS NAMED | P1 NOT REFUSED (INVALID)
  kold OUT OLD      -> KOLD PASS | KOLD FAIL (every field of G1, G2, G3, G5, L2_beta, L4_beta equal, timings aside)
  plant OUT OLD     -> P2 comparison FIRED | NOT FIRED
  counted OUT T3 OLD OLDT3 -> one line per gate, then MEL READING
  slope NEW P2 P2B OLD     -> REPORTED slope lines (never gated)"""
import json, sys
from flint import arb, ctx, fmpq
ctx.prec = 256
BAR = arb("1e-17"); REL_T3 = arb("1e-6")
V23_L2 = arb("-4.774821150e-5")
NAN = arb("nan")


def ball(s):
    try: v = arb(s.strip())
    except Exception: return NAN
    return v if v.is_finite() else NAN


def rd(fn): return json.load(open(fn))


def close(a, b, bar=BAR):
    """|a - b| <= bar for every pair of values in the balls; NaN -> False"""
    return bool(abs(a - b).upper() <= bar) if (a.is_finite() and b.is_finite()) else False


def apart(a, b, bar=BAR):
    """|a - b| > bar for every pair of values; NaN -> False"""
    return bool(abs(a - b).lower() > bar) if (a.is_finite() and b.is_finite()) else False


def p1(fn):
    d = rd(fn).get("G1p", {}); cl = d.get("clauses", {})
    bad = sorted(k for k, v in cl.items() if v is not True)
    named = {"dR_contains_0", "Z_contains_0"}
    ok = d.get("PASS") is False and named <= set(bad) and cl.get("tex_strings_match") is True and cl.get("krawczyk_inside") is True
    return ("P1 REFUSED AS NAMED" if ok else "P1 NOT REFUSED (INVALID)") + f" (failed clauses {bad})", ok


def strip(v): return {k: x for k, x in v.items() if k != "seconds"}


def kold(fn, old):
    a, b = rd(fn), rd(old); diffs = []
    for k in ("G1", "G2", "G3", "G5", "L2_beta", "L4_beta"):
        x, y = a.get(k), b.get(k)
        if not isinstance(x, dict) or not isinstance(y, dict): diffs.append(k + " missing"); continue
        for f in sorted(set(strip(x)) | set(strip(y))):
            if strip(x).get(f) != strip(y).get(f): diffs.append(f"{k}.{f}: {x.get(f)} vs {y.get(f)}")
    return ("KOLD PASS (G1, G2, G3, G5, L2_beta, L4_beta reproduce CHECKS.json, timings aside)" if not diffs else "KOLD FAIL " + "; ".join(diffs[:6])), not diffs


def plant(fn, old):
    a, b = ball(rd(fn)["L2_beta"]["value"]), ball(rd(old)["L2_beta"]["value"])
    ok = apart(a, b)
    return (f"P2 comparison FIRED (|L2_plant - L2_old| > 1e-17 for every pair)" if ok else "P2 comparison NOT FIRED") + f" ; |diff| {abs(a - b).str(6)}", ok


def t3_from(C, q):
    return C * (q * (1 + q) / (1 - q) ** 3 - q - 4 * q * q)


def counted(fn, t3fn, oldfn, oldt3fn):
    d, t, o, ot = rd(fn), rd(t3fn), rd(oldfn), rd(oldt3fn); out = []
    def g(name, ok, why=""): out.append((name, bool(ok), why))
    for k in ("G1p", "G2", "G3", "G5", "G5_full"): g(k, d.get(k, {}).get("PASS") is True, str([c for c, v in d.get("G1p", {}).get("clauses", {}).items() if v is not True]) if k == "G1p" else "")
    L2, L4 = ball(d.get("L2_beta", {}).get("value", "nan")), ball(d.get("L4_beta", {}).get("value", "nan"))
    L1 = ball(d.get("L1_beta", {}).get("value", "nan"))
    g("L2 excludes 0", L2.is_finite() and not L2.contains(0)); g("L2 against V23 1e-9 relative", L2.is_finite() and bool(abs(L2 - V23_L2).upper() <= abs(V23_L2) * arb("1e-9")))
    g("G4 parity L1 contains 0", L1.is_finite() and L1.contains(0))
    for k in ("L2_M", "L2_a"):
        v = ball(d.get(k, {}).get("value", "nan")); g("C-Kerr " + k, v.is_finite() and v.contains(0) and bool(v.rad() <= abs(L2).lower() * arb("1e-6")))
    sv = ball(d.get("L1_sabotage", {}).get("value", "nan")); g("sabotage excludes 0", sv.is_finite() and not sv.contains(0))
    oL2, oL4 = ball(o["L2_beta"]["value"]), ball(o["L4_beta"]["value"])
    cmp2, cmp4 = close(L2, oL2), close(L4, oL4); g("comparison L2 <= 1e-17", cmp2, (L2 - oL2).str(5)); g("comparison L4 <= 1e-17", cmp4, (L4 - oL4).str(5))
    pts = [p for p in t.get("points", []) if p.get("role") == "counted"]; ok1 = len(pts) == 1 and pts[0].get("sigma") == "0.13" and pts[0].get("tau") == "0.6" and pts[0].get("status") == "COUNTED"
    p = pts[0] if pts else {}
    g("T3 point (0.13, 0.6) COUNTED", ok1); g("T3 known value", t.get("known_value_control", {}).get("ok") is True); g("T3 must-fail points INVALID-POINT", t.get("controls_pass") is True and sum(1 for x in t.get("points", []) if x.get("role") == "control") == 2)
    g("T3 gates n2, n4", p.get("gate_n2") is True and p.get("gate_n4") is True); g("T3 RA gate", p.get("ra_gate", {}).get("ok") is True); g("T3 level printed", t.get("level") == "printed")
    C, q, T3 = ball(p.get("C", "nan")), ball(p.get("q", "nan")), ball(p.get("T3", "nan"))
    T3r = t3_from(C, q); mr = abs(L2).lower() - 4 * abs(L4).upper() - arb(T3r.upper()) if (C.is_finite() and q.is_finite() and L2.is_finite() and L4.is_finite()) else NAN
    g("T3 recomputed from C, q", T3.is_finite() and T3r.is_finite() and bool(abs(T3r - T3).upper() <= T3 * arb("1e-9")))
    g("margin > 0 (recomputed)", mr.is_finite() and bool(mr.lower() > 0), mr.str(8)); g("margin flag", p.get("closes") is True)
    oq = [x for x in ot["points"] if x["sigma"] == "0.13" and x["tau"] == "0.6" and x["role"] == "counted"][0]; oT3 = ball(oq["T3"])
    g("comparison T3 within 1e-6 relative", T3.is_finite() and bool(abs(T3 - oT3).upper() <= oT3.lower() * REL_T3))
    ok = all(x[1] for x in out)
    lines = [f"GATE {n}: {'PASS' if v else 'FAIL'}" + (f" ({w})" if w else "") for n, v, w in out]
    if ok: lines.append("MEL READING PRINTED LEVEL: CERTIFIED-NONDEGENERATE (margin " + mr.str(8) + ")")
    else: lines.append("MEL READING PRINTED LEVEL: NOT CERTIFIED (failed: " + ", ".join(n for n, v, _ in out if not v) + ")")
    return lines, ok


def slope(new, fp2, fp2b, old):
    n, o = rd(new), rd(old); L = ball(n["L2_beta"]["value"]); oL = ball(o["L2_beta"]["value"])
    E = arb(fmpq(93528150456799871854, 10 ** 20)); Lm = arb(fmpq(12972532035607280691, 10 ** 18))
    SE = (ball(rd(fp2)["L2_beta"]["value"]) - L) / (E * arb("1e-9")); SL = (ball(rd(fp2b)["L2_beta"]["value"]) - L) / (Lm * arb("1e-9"))
    dE, dL = E - ball(o["G1"]["E"]), Lm - ball(o["G1"]["L"])
    pred = SE * dE + SL * dL; obs = L - oL; diff = obs - pred
    inside = diff.is_finite() and diff.contains(0)
    return [f"SLOPE (REPORTED, not gated) S_E {SE.str(6)} S_L {SL.str(6)} ; E_p - E* {dE.str(5)} L_p - L* {dL.str(5)}",
            f"SLOPE predicted L2 shift {pred.str(5)} ; observed L2_new - L2_old {obs.str(5)} ; difference {diff.str(5)} : " + ("agrees within the radii" if inside else "FINDING (outside the radii)")]


if __name__ == "__main__":
    a = sys.argv[1:]
    if a[0] == "p1": l, ok = p1(a[1]); print(l); sys.exit(0 if ok else 3)
    if a[0] == "kold": l, ok = kold(a[1], a[2]); print(l); sys.exit(0 if ok else 3)
    if a[0] == "plant": l, ok = plant(a[1], a[2]); print(l); sys.exit(0 if ok else 3)
    if a[0] == "counted":
        l, ok = counted(*a[1:5]); print("\n".join(l)); sys.exit(0 if ok else 3)
    if a[0] == "slope": print("\n".join(slope(*a[1:5]))); sys.exit(0)
    sys.exit(2)
