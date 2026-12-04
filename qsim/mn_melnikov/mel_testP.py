"""mel_testP.py -- self-test of the new gate, level code and reader (PREREG_PRINTED_LEVEL.md), written before any run. Seconds. Usage: python -I mel_testP.py"""
import copy, json, os, sys, tempfile
from pathlib import Path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from flint import arb, ctx, fmpq
import mel_certP as P, mel_readP as R
ctx.prec = 128                                       # the reader sets 256 on import; the level code runs at 128
d = Path(tempfile.mkdtemp()); ok = True; n = 0


def ck(label, got, want):
    global ok, n; n += 1; good = got == want; ok &= good
    if not good: print(label, "WRONG", got, "want", want)


# --- TeX single source
ck("tex level found", P.tex_level(), ("0.93528150456799871854", "12.972532035607280691"))
orig = P.TEX; txt = orig.read_text()
def tex(t): f = d / "t.tex"; f.write_text(t); return f
line = r"\[ E=0.93528150456799871854,\qquad L=12.972532035607280691, \]"
assert txt.count(line) == 1
P.TEX = tex(txt + "\n" + line); ck("two displays -> None", P.tex_level(), None)
P.TEX = tex(txt.replace(line, "x")); ck("no display -> None", P.tex_level(), None)
P.TEX = tex(txt.replace(line, line.replace("98718", "98719", 1)))
lv = P.level_printed(strings=("0.93528150456799871854", "12.972532035607280691")); cl, _ = P.gate_G1p(lv); ck("code strings differ from TeX -> gate fails", cl["tex_strings_match"], False)
P.TEX = orig
# --- exact mode: the old level, same printed strings as CHECKS.json
old = json.loads((P.HERE / "CHECKS.json").read_text()); lv = P.level("exact"); o = P.Orbit(lv)
ck("exact E L Q rt r4 kappa Ups m", [str(lv["E"]), str(lv["L"]), str(lv["Q"]), str(o.rt), str(o.r4), str(o.kap), str(o.Ups), str(o.m)], [old["G1"][k] for k in ("E", "L", "Q", "rt", "r4", "kappa", "Upsilon", "m")])
# --- printed and plants
lv = P.level("printed"); cl, _ = P.gate_G1p(lv, P.Orbit(lv)); ck("printed passes every clause", all(cl.values()), True)
for m, bad in (("p1", {"dR_contains_0", "Z_contains_0", "deflation_remainders_contain_0"}), ("p2", {"tex_strings_match", "ru_near_16", "zm_near_half"}), ("p2b", {"tex_strings_match", "ru_near_16", "zm_near_half"})):
    lv = P.level(m); cl, _ = P.gate_G1p(lv, P.Orbit(lv)); ck(m + " failed clauses", {k for k, v in cl.items() if not v}, bad)
# gate on broken inputs: NaN and a wrong Q
lv = P.level("printed"); lv["Q"] = arb("nan"); cl, _ = P.gate_G1p(lv); ck("NaN Q fails R, dR, Z, Q_pos", {"R_contains_0", "dR_contains_0", "Z_contains_0", "Q_pos"} <= {k for k, v in cl.items() if not v}, True)
lv = P.level("printed"); lv["Q"] = lv["Q"] + arb("1e-10"); cl, _ = P.gate_G1p(lv); ck("wrong Q fails", cl["R_contains_0"] or cl["Z_contains_0"], False)
lv = P.level("printed"); lv["radius"] = 1.0; cl, _ = P.gate_G1p(lv); ck("wide radius fails", cl["radius_lt_1e_25"], False)
# --- reader
def w(name, obj): f = d / name; f.write_text(json.dumps(obj)); return str(f)
def mk(**kw):
    x = copy.deepcopy(old); x["G1p"] = dict(PASS=True, clauses={"a": True}); x.update(kw); return x
t0 = json.loads((P.HERE / "T3.json").read_text())
pt = copy.deepcopy([p for p in t0["points"] if p["sigma"] == "0.13" and p["tau"] == "0.6"][0])
def t3(**kw):
    q = copy.deepcopy(pt); q.update({k: v for k, v in kw.items() if k in q or k in ("ra_gate", "gate_n2", "gate_n4")})
    return dict(level=kw.get("level", "printed"), known_value_control=dict(ok=kw.get("kv", True)), controls_pass=kw.get("cp", True), points=[dict(role="control", status="INVALID-POINT"), dict(role="control", status="INVALID-POINT"), q])
f_old, f_t = w("old.json", old), w("ot.json", t0)
full = mk(); t3f = w("t3.json", t3()); r, okk = R.counted(w("n.json", full), t3f, f_old, f_t); ck("counted passes on the old numbers (G1p stubbed)", (okk, [x for x in r if "FAIL" in x]), (True, []))
def bad(label, obj=None, t=None): _, k = R.counted(w("b.json", obj if obj is not None else full), w("bt.json", t if t is not None else t3()), f_old, f_t); ck("counted must fail: " + label, k, False)
bad("gate G1p False", mk(G1p=dict(PASS=False, clauses={"a": False})))
bad("G5_full missing", {k: v for k, v in full.items() if k != "G5_full"})
x = mk(); x["L2_beta"]["value"] = "[-4.7748211497464e-5 +/- 6.81e-17]"; bad("L2 radius wider than the bar", x)
x = mk(); x["L2_beta"]["value"] = "[-4.774821149e-5 +/- 1e-18]"; bad("L2 moved by 2e-16", x)
x = mk(); x["L2_beta"]["value"] = "nan"; bad("L2 NaN", x)
x = mk(); x["L2_M"]["value"] = "[1.0e-10 +/- 1e-12]"; bad("Kerr control excludes 0", x)
x = mk(); x["L1_sabotage"]["value"] = "[0 +/- 1e-3]"; bad("sabotage contains 0", x)
x = mk(); x["L1_beta"]["value"] = "[1e-3 +/- 1e-9]"; bad("parity excludes 0", x)
bad("T3 known value", t=t3(kv=False)); bad("T3 must-fail not refused", t=t3(cp=False)); bad("T3 level not printed", t=t3(level="exact")); bad("T3 not counted", t=t3(status="INVALID-POINT"))
bad("gate n2 False", t=t3(gate_n2=False)); bad("T3 doubled", t=t3(T3="[6.5e-5 +/- 1e-10]")); bad("C changed (recompute disagrees)", t=t3(C="[16.5 +/- 1e-10]"))
bad("RA gate fail", t=t3(ra_gate=dict(ok=False)))
tt = t3(); tt["points"] = tt["points"][:1] + tt["points"][2:]; bad("one control missing", t=tt)
tt = t3(); tt["points"].append(copy.deepcopy(tt["points"][2])); bad("two counted points", t=tt)
x = copy.deepcopy(full); x["L4_beta"]["value"] = "[-5.3e-9 +/- 1e-15]"; bad("L4 moved", x)
# kold
ck("kold same", R.kold(f_old, f_old)[1], True)
for k, fld, v in (("L2_beta", "value", "x"), ("G1", "kappa", "y"), ("L4_beta", "evals", 1), ("G3", "worst_rel", 0.5)):
    y = copy.deepcopy(old); y[k][fld] = v; ck(f"kold detects {k}.{fld}", R.kold(w("k.json", y), f_old)[1], False)
y = copy.deepcopy(old); y["L2_beta"]["seconds"] = 1; ck("kold ignores timings", R.kold(w("k.json", y), f_old)[1], True)
y = {k: v for k, v in old.items() if k != "L4_beta"}; ck("kold missing L4", R.kold(w("k.json", y), f_old)[1], False)
# p1 and plant readers
ck("p1 refused as named", R.p1(w("p1.json", dict(G1p=dict(PASS=False, clauses=dict(dR_contains_0=False, Z_contains_0=False, tex_strings_match=True, krawczyk_inside=True)))))[1], True)
ck("p1 passes -> INVALID", R.p1(w("p1.json", dict(G1p=dict(PASS=True, clauses=dict(dR_contains_0=True, Z_contains_0=True, tex_strings_match=True, krawczyk_inside=True)))))[1], False)
ck("p1 refused for another reason -> INVALID", R.p1(w("p1.json", dict(G1p=dict(PASS=False, clauses=dict(dR_contains_0=True, Z_contains_0=True, tex_strings_match=False, krawczyk_inside=True)))))[1], False)
ck("plant same -> NOT FIRED", R.plant(f_old, f_old)[1], False)
y = copy.deepcopy(old); y["L2_beta"]["value"] = "[-4.77482e-5 +/- 1e-12]"; ck("plant moved -> FIRED", R.plant(w("pl.json", y), f_old)[1], True)
# slope: synthetic exact linear shift must agree; a wrong one must be a FINDING
new = copy.deepcopy(old); new["L2_beta"]["value"] = "[-4.77482114974644e-5 +/- 1e-25]"; oo = copy.deepcopy(old); oo["L2_beta"]["value"] = "[-4.77482114974644e-5 +/- 1e-25]"
a = copy.deepcopy(old); a["L2_beta"]["value"] = "[-4.77482114974644e-5 +/- 1e-25]"
sl = R.slope(w("s.json", new), w("sE.json", a), w("sL.json", a), w("so.json", oo)); ck("slope zero shift agrees", sl[1].endswith("agrees within the radii"), True)
bb = copy.deepcopy(old); bb["L2_beta"]["value"] = "[-4.0e-5 +/- 1e-25]"; sl = R.slope(w("s.json", new), w("sE.json", bb), w("sL.json", bb), w("so.json", oo)); ck("slope big slope vs zero shift -> FINDING", "FINDING" in sl[1], True)
print("MEL PRINTED-LEVEL SELFTEST " + ("PASS" if ok else "FAIL") + f" ({n} cases)"); sys.exit(0 if ok else 1)
