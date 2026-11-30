"""Tier 2a field comparison at Option 0's new beta values (the Bridge's read of OPTION0_RESULT.md, Item 1).
Claude Opus 5.5 (Quantum), 2026-12-01. It REUSES compare.py's functions UNCHANGED (load_indep: the FROZEN
indep/mn_indep.py, sha checked against indep/FREEZE.txt; load_points: the registered 97 points; indep_vals; header:
hdr_eval_true, the S2 header gen/mn_field.h in MPFR-160 intervals; compare: TIER2A_PREREG's tolerance
|indep - ref| <= rad(ref) + 1e-20 * S_c). Fixed before the run (this commit):
  - hdr_eval_true and hdr_eval_sab must match their sha256 in the committed HARNESS_SHA.txt (fail closed).
  - REPRO: at the original beta in {0, +3/100, -3/100}, every component's (S, worst_rel, n_outside, ok) must equal
    compare_result.json exactly; otherwise INVALID.
  - NEW: at beta in {+-1/1000, +-3/1000, +-1/100}, every component (H, V, f0..f3) must be ok (n_outside = 0): AGREE.
  - MUST-FAIL: (mfb) indep at beta = 1/1000 against the header at 3/1000 must disagree on at least one component
    (beta-discrimination at small beta); (mf1) the sab header at 1/100 must disagree; otherwise INVALID.
Usage: python -I compare_o0.py   -> compare_o0_result.json"""
import hashlib, json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import compare as C

NEW = ["1/1000", "-1/1000", "3/1000", "-3/1000", "1/100", "-1/100"]
ORIG = {"0": "0", "+3/100": "3/100", "-3/100": "-3/100"}
COMPS = ["H", "V", "f0", "f1", "f2", "f3"]


def main():
    shas = dict(l.split()[::-1] for l in open(os.path.join(HERE, "HARNESS_SHA.txt")) if l.strip())
    for b in ("hdr_eval_true", "hdr_eval_sab"):
        h = hashlib.sha256(open(os.path.join(HERE, b), "rb").read()).hexdigest()
        if shas.get(b) != h: raise SystemExit("%s sha256 %s does not match HARNESS_SHA.txt" % (b, h))
    M, sha = C.load_indep(); pts = C.load_points(); R = dict(indep_sha=sha, n_points=len(pts), tol="1e-20 x S_c", harness_sha_ok=True)
    ref = json.load(open(os.path.join(HERE, "compare_result.json")))["vs_header"]
    R["repro"] = {}
    for nm, b in ORIG.items():
        r = C.compare(C.indep_vals(M, b, pts), C.header("hdr_eval_true", b, pts), COMPS)
        R["repro"][nm] = dict(identical=json.loads(json.dumps(r, default=str)) == ref[nm], result=r)
    R["new"] = {b: C.compare(C.indep_vals(M, b, pts), C.header("hdr_eval_true", b, pts), COMPS) for b in NEW}
    R["mfb_beta_swap"] = C.compare(C.indep_vals(M, "1/1000", pts), C.header("hdr_eval_true", "3/1000", pts), COMPS)
    R["mf1_sab_1e-2"] = C.compare(C.indep_vals(M, "1/100", pts), C.header("hdr_eval_sab", "1/100", pts), COMPS)
    repro = all(v["identical"] for v in R["repro"].values())
    new_ok = all(c["ok"] for b in R["new"].values() for c in b.values())
    mfb = any(not c["ok"] for c in R["mfb_beta_swap"].values()); mf1 = any(not c["ok"] for c in R["mf1_sab_1e-2"].values())
    R["must_fail_fired"] = dict(mfb=mfb, mf1=mf1)
    R["VERDICT"] = "AGREE" if (repro and new_ok and mfb and mf1) else ("INVALID" if not (repro and mfb and mf1) else "DISAGREEMENT")
    json.dump(R, open(os.path.join(HERE, "compare_o0_result.json"), "w"), indent=1, default=str)
    print(json.dumps(dict(VERDICT=R["VERDICT"], repro={k: v["identical"] for k, v in R["repro"].items()},
                          new={b: max(float(c["worst_rel"]) for c in v.values()) for b, v in R["new"].items()},
                          new_outside={b: sum(c["n_outside"] for c in v.values()) for b, v in R["new"].items()},
                          must_fail=R["must_fail_fired"]), indent=1))


if __name__ == "__main__":
    main()
