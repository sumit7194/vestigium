"""Option 0 Tier-1 re-check (OPTION0_PREREG.md): every Option 0 decision re-evaluated from the dumped enclosures by
tier1_check.py's checker functions (python-flint/Arb; read CORRECT by the Bridge in A13.2), UNCHANGED. This file
only points them at o0/<label>/ and adds the registered plants. Its verdicts count only after a non-author read of
this wrapper. Claude Opus 5.5 (Quantum), 2026-11-30.
Usage: python -I o0_tier1.py run | mustfail"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import tier1_check as T

O0 = os.path.join(HERE, "o0")
LABELS = ("p1e-3", "m1e-3", "p3e-3", "m3e-3", "p1e-2", "m1e-2", "m3e-2")
PLANT = "p1e-3"                                                       # the tightest predicted margin


def check(lab, spec_dir, dump_dir, mut=None):
    dfp, dco, dbv = (T.dump(os.path.join(dump_dir, n + ".dump")) for n in ("fp", "cone", "bvp"))
    if mut: mut(dfp, dco, dbv)
    spf, spc, spb = (T.spec(os.path.join(spec_dir, n + ".spec")) for n in ("fp", "cone", "bvp"))
    if spb["c"] != spf["w"] or spc["c"] != spf["w"]: raise T.CheckFail(lab + ": frame centre differs from the certified fp centre")
    f = T.check_fp(lab, dfp, spf); co = T.check_cone(lab, dco, spc, spb, f["rho"]); b = T.check_bvp(lab, dbv, spb, T.norm_inf_v, co.pop("_dstar"))
    b.pop("_p", None)
    certified = bool(f["ok"] and co["ok"] and b["ok"] and not b["vx_contains0"] and not b["vpx_contains0"])
    return dict(fp=f, cone=co, bvp=b, CERTIFIED=certified)


def run():
    out = {}
    for lab in LABELS:
        d = os.path.join(O0, lab)
        if not os.path.exists(os.path.join(d, "bvp.dump")): out[lab] = dict(missing=True, CERTIFIED=False); continue   # the Bridge's read: explicit
        try: out[lab] = check(lab, d, d)
        except T.CheckFail as e: out[lab] = dict(CHECKFAIL=str(e), CERTIFIED=False)
    try: out["c0_mn"] = check("c0_mn", os.path.join(HERE, "s2", "mn"), os.path.join(O0, "c0_mn"))   # baseline: must certify
    except T.CheckFail as e: out["c0_mn"] = dict(CHECKFAIL=str(e), CERTIFIED=False)
    return out


def mustfail():
    """each plant must FIRE (CERTIFIED False, or a CheckFail); the baseline (no plant) must certify."""
    d = os.path.join(O0, PLANT); rep = dict(baseline=check(PLANT, d, d)["CERTIFIED"])
    def p1(a, b, c):                                                  # a flipped sign in a v-chain matrix entry (S2's m3)
        lo, hi = c[("bvp_ball4", "D", 1, 0)]; c[("bvp_ball4", "D", 1, 0)] = (-hi, -lo)
    def p2(a, b, c):                                                  # a point image P(z_3) x-entry shifted by 2 r_bvp (S2's m1p)
        k = ("bvp_pt3", "P", 0, 0); lo, hi = c[k]; s_ = 2 * c[("bvp", "r", 0, 0)][1]; c[k] = (lo + s_, hi + s_)
    for nm, mut in (("P1_sign_flip", p1), ("P2_shift_P_2r", p2)):
        try: rep[nm] = dict(fired=not check(PLANT, d, d, mut)["CERTIFIED"])
        except T.CheckFail as e: rep[nm] = dict(fired=True, CheckFail=str(e))
    try:                                                              # P3: S2's Kerr (beta = 0) dumps through THIS wrapper
        k = check("kerr_i", os.path.join(HERE, "s2", "kerr_i"), os.path.join(HERE, "s2v4", "kerr_i"))
        rep["P3_kerr_through_wrapper"] = dict(fired=not k["CERTIFIED"], vx_contains0=k["bvp"]["vx_contains0"])
    except T.CheckFail as e: rep["P3_kerr_through_wrapper"] = dict(fired=True, CheckFail=str(e))
    def tm(fn, txt):                                                  # P4: one D endpoint of the plant's bvp dump -> nan (S2's m2)
        if not fn.endswith(os.path.join(PLANT, "bvp.dump")): return txt
        out, done = [], False
        for ln in txt.splitlines():
            p = ln.split()
            if not done and p[1] == "D": p[5] = "nan"; done = True
            out.append(" ".join(p))
        return "\n".join(out)
    T._TEXT_MUT = tm
    try: rep["P4_nan"] = dict(fired=not check(PLANT, d, d)["CERTIFIED"])
    except T.CheckFail as e: rep["P4_nan"] = dict(fired=True, CheckFail=str(e))
    finally: T._TEXT_MUT = None
    rep["ALL_FIRED"] = all(v["fired"] for k, v in rep.items() if k.startswith("P")) and rep["baseline"]
    return rep


if __name__ == "__main__":
    mode = sys.argv[1] if len(sys.argv) > 1 else "run"
    res = run() if mode == "run" else mustfail()
    print(json.dumps(res, indent=1, default=str))
    json.dump(res, open(os.path.join(HERE, "o0_tier1_%s.json" % mode), "w"), indent=1, default=str)
