"""Self-test of d1_read.py on synthetic series with known answers (written before any D1 run). Usage: python -I d1_read_test.py"""
import os, sys, json, math, subprocess, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))


def wid(step, t, h, hull, aff, exc, tag="step"):
    f = lambda v: " ".join("%.3e" % x for x in v)
    return f"WID {tag} step {step} t {t:.6f} h {h:.3e} hull {f(hull)} aff {f(aff)} exc {f(exc)} J1 w 1.000e-01 mag 1.000e+00"


def series(rate, scale, tmax, dt=0.8, aff=(1e-2, 1e-3, 4e-3, 2e-2), seed=2.7e-2, wiggle=0.0):
    L = [wid(0, 0.0, 0.0, [aff[0], 0, aff[2], aff[3] + seed * scale], list(aff), [0, 0, 0, seed * scale], "start")]
    t = 0.0; k = 0
    while t < tmax - 1e-9:
        k += 1; t = min(t + dt, tmax)
        g = math.exp(rate * t + wiggle * math.sin(t)) * scale
        exc = [1e-3 * g, 5e-4 * g, 7e-3 * g, 3e-2 * g]
        L.append(wid(k, t, dt, [a + e for a, e in zip(aff, exc)], list(aff), exc))
    return L


def write(d, name, lines, done=True):
    fn = os.path.join(d, name)
    with open(fn, "w") as f:
        f.write("RUN diag spec x field mn\nCOVERAGE OK ; r3 1 1 1\n" + "\n".join(lines) + "\n")
        if done: f.write("RESULT d0 diag TIMEMAP_DONE\n")
    return fn


def floatjson(d, files, srate, ws):
    runs = {}
    for fn, w in zip(files, ws):
        ser = []
        for ln in open(fn):
            t = ln.split()
            if t[:2] == ["WID", "step"]:
                tt = float(t[5]); ser.append(dict(t=tt, lnsigR=srate * (tt - 5.6) + 0.02 * math.sin(3 * tt), U=0.0, aff_f=[0, 0, 0, 0]))
        runs[fn] = dict(w=w, series=ser, tref=5.6)
    F = dict(runs=runs, full=dict(Lambda_full=srate * 370, aff_f_end=[7.5e-3, 0, 0, 0]),
             controls=dict(PASS=True, sigma0=1.0, C_sig0=True, symp_rel_max=1e-12, C_symp=True, aff_dev=[0] * 4, aff_tol=[1] * 4, C_aff=True))
    fn = os.path.join(d, "float.json"); json.dump(F, open(fn, "w")); return fn


def run(args):
    r = subprocess.run([sys.executable, "-I", os.path.join(HERE, "d1_read.py")] + args, capture_output=True, text=True)
    last = [l for l in r.stdout.splitlines() if l.startswith("D1 READINGS") or l.startswith("READING D1")]
    return r.stdout, (last[-1] if last else r.stderr)


def case(d, name, base_rate, srate, c0_rate, p, zs_scale, det_break=False):
    base = series(base_rate, 1.0, 41.0)
    det = base[:13] + [wid(13, 10.0, 0.1, [1] * 4, [1] * 4, [1] * 4)]
    if det_break: det[5] = det[5].replace("e-0", "e+0", 1)
    fB = write(d, name + "_base", base); fD = write(d, name + "_det", det)
    fC = write(d, name + "_c0", series(c0_rate, 1.0, 35.0)); fN = write(d, name + "_n1", series(base_rate, 1.0, 35.0))
    fW = write(d, name + "_w3", series(base_rate, 10.0 ** -p, 35.0)); fZ = write(d, name + "_zs", series(base_rate, zs_scale, 35.0, seed=0.0))
    F = floatjson(d, [fB, fW], srate, [1e-2, 1e-3])
    return run([F, fB, fD, fC, fN, fW, "-", fZ])


def main():
    d = tempfile.mkdtemp(); ok = True
    checks = [
        ("tracks", dict(base_rate=0.15, srate=0.15, c0_rate=0.15, p=2, zs_scale=0.9), ['"A": "TRACKS"', '"D": "p ~ 2"', "SEGMENT", "PER-STEP"]),
        ("exceeds_jets", dict(base_rate=0.40, srate=0.15, c0_rate=0.10, p=1, zs_scale=0.2), ['"A": "EXCEEDS"', '"D": "p ~ 1"', "JETS DRIVE", "SEED DOMINATES"]),
        ("exceeds_notjets", dict(base_rate=0.40, srate=0.15, c0_rate=0.40, p=2, zs_scale=0.9), ['"A": "EXCEEDS"', "NOT THE JETS"]),
        ("det_fail", dict(base_rate=0.15, srate=0.15, c0_rate=0.15, p=2, zs_scale=0.9, det_break=True), ["READING D1 INVALID"]),
    ]
    for name, kw, want in checks:
        out, last = case(d, name, **kw)
        good = all(w in last for w in want); ok &= good
        print(f"{name}: {'ok' if good else 'WRONG'} -> {last}")
        if not good: print(out)
    print("D1 READER SELFTEST " + ("PASS" if ok else "FAIL")); sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
