#!/usr/bin/env python3
"""Launch guard (the Bridge's fleet rule, 2026-11-30). Adapted for this repo by Claude Opus 5.5 (Quantum) from ansatz's
tools/launch_guard.py (conjecture_machine 293c5b0, same owner, MIT).

The rule: a launch must never depend on a shell chain such as `commit && ... ; launch`. Run every new launch through
tools/guarded_launch.sh. It calls `check` here, and starts nothing unless the check passes.

  check  [--repo R] --head H [--cwd D] [--paths a,b] [--code-dirs tools] [--log F] -- <command ...>
      REFUSES (exit 7, nothing started) unless ALL of these hold:
      (1) HEAD equals the launch hash H (the full hash starts with H; H is at least 7 hex characters).
      (2) Every FILE the command names is committed. A file argument is any argument that, resolved against D (the
          launch's working directory) and then against R, is an existing file inside R. Each must be tracked, with no
          staged and no unstaged change against HEAD.
          - A compiled program is untracked by design. It passes ONLY through its build stamp (<prog>.buildstamp,
            written by `build` below), and only if:
            - the program's sha256 equals the stamp's;
            - every source and header the stamp lists is tracked and clean;
            - each of those files' HEAD blob equals the blob it was built from.
          - Anything else untracked is refused.
      (3) The --paths given, and the --code-dirs (default: tools), have no staged or unstaged changes. A code-dir
          has no untracked code files (.py .sh .cpp .h .hpp .jl .rs).
      (4) For a launched .py script, its own directory (its import path) has no untracked .py files.
      Either way, ONE line goes to --log (default <R>/scratch/launch_guard.log) and to stdout, with OK or REFUSED and
      the reasons.
  build  [--repo R] --prog P --files src,dep,... [--cwd D] -- <build command ...>
      Hashes the listed files (git blob ids), runs the build, and hashes them again. If they changed during the build,
      it refuses. Otherwise it writes P.buildstamp: the files' blob ids, P's sha256, the time and the command.
      A dirty file may be built (for development), but a launch check will then refuse that program until it is
      rebuilt from committed files.
"""
import argparse
import datetime
import hashlib
import json
import os
import subprocess
import sys

CODE_EXT = (".py", ".sh", ".cpp", ".h", ".hpp", ".jl", ".rs")


def git(repo, *a):
    return subprocess.run(["git", "-C", repo, *a], capture_output=True, text=True)


def toplevel(start):
    r = git(start, "rev-parse", "--show-toplevel")
    return r.stdout.strip() if r.returncode == 0 else os.path.abspath(start)


def sha256(p):
    h = hashlib.sha256()
    with open(p, "rb") as fh:
        for b in iter(lambda: fh.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()


def rel(repo, p):
    return os.path.relpath(os.path.realpath(p), os.path.realpath(repo))


def inside(repo, p):
    r = rel(repo, p)
    return not (r == ".." or r.startswith(".." + os.sep))


def blob(repo, relp):                       # working-tree content's git blob id
    return git(repo, "hash-object", "--", relp).stdout.strip()


def tracked_clean(repo, relp, why):
    if git(repo, "ls-files", "--error-unmatch", "--", relp).returncode != 0:
        why.append(f"untracked: {relp}")
        return False
    if git(repo, "diff", "--quiet", "HEAD", "--", relp).returncode != 0:
        why.append(f"uncommitted change (staged or unstaged): {relp}")
        return False
    return True


def check_stamp(repo, prog_abs, why):
    st = prog_abs + ".buildstamp"
    pr = rel(repo, prog_abs)
    try:
        s = json.load(open(st))
    except Exception as e:                  # noqa: BLE001 - any unreadable stamp is a refusal
        why.append(f"untracked program without a readable build stamp: {pr} ({type(e).__name__})")
        return
    if sha256(prog_abs) != s.get("prog_sha256"):
        why.append(f"program {pr} differs from its build stamp (rebuilt or modified after stamping)")
    files = s.get("files", {})
    if not files:
        why.append(f"build stamp of {pr} lists no source files")
    for f, b in files.items():
        if not tracked_clean(repo, f, why):
            continue
        hb = git(repo, "rev-parse", f"HEAD:{f}").stdout.strip()
        if hb != b:
            why.append(f"{pr} was built from a {f} that is not the committed one (blob {b[:10]} vs HEAD {hb[:10]})")


def cmd_check(a, cmd):
    repo = toplevel(a.repo or os.path.dirname(os.path.abspath(__file__)))
    cwd = os.path.abspath(a.cwd) if a.cwd else repo
    why = []
    full = git(repo, "rev-parse", "HEAD").stdout.strip()
    want = a.head.strip().lower()
    if len(want) < 7 or any(c not in "0123456789abcdef" for c in want):
        why.append(f"the launch hash {a.head!r} is not >= 7 hex characters")
    elif not full.startswith(want):
        why.append(f"HEAD {full[:12] or '?'} is not the launch hash {want}")
    if not cmd:
        why.append("no command given")
    named = []
    for x in cmd:
        for base in ([cwd, repo] if not os.path.isabs(x) else [""]):
            p = os.path.join(base, x) if base else x
            if os.path.isfile(p):
                if inside(repo, p):
                    named.append(os.path.realpath(p))
                break
    for p in dict.fromkeys(named):
        r = rel(repo, p)
        if git(repo, "ls-files", "--error-unmatch", "--", r).returncode != 0 and os.path.exists(p + ".buildstamp"):
            check_stamp(repo, p, why)
        else:
            tracked_clean(repo, r, why)
        if r.endswith(".py"):
            d = os.path.dirname(r) or "."
            u = [x for x in git(repo, "ls-files", "--others", "--exclude-standard", "--", d).stdout.split()
                 if x.endswith(".py") and os.path.dirname(x) == os.path.dirname(r)]
            if u:
                why.append(f"untracked .py beside the launched script {r}: {u}")
    extra = [x for x in a.paths.split(",") if x]
    for x in extra:
        if not os.path.exists(os.path.join(repo, x)):
            why.append(f"path not found: {x}")
    dirs = [d for d in a.code_dirs.split(",") if d and os.path.isdir(os.path.join(repo, d))]
    chk = [x for x in extra if os.path.exists(os.path.join(repo, x))] + dirs
    if chk and git(repo, "diff", "--quiet", "HEAD", "--", *chk).returncode != 0:
        why.append(f"uncommitted changes: {git(repo, 'diff', '--name-only', 'HEAD', '--', *chk).stdout.split()}")
    for d in dirs:
        u = [x for x in git(repo, "ls-files", "--others", "--exclude-standard", "--", d).stdout.split()
             if x.endswith(CODE_EXT)]
        if u:
            why.append(f"untracked code in {d}: {u}")
    ok = not why
    line = (f"{datetime.datetime.now():%F %T} LAUNCH_GUARD {'OK' if ok else 'REFUSED'} repo {repo} HEAD {full[:12]} "
            f"launch-hash {want} cwd {rel(repo, cwd)} files {[rel(repo, p) for p in dict.fromkeys(named)]} "
            f"dirs {dirs} cmd {' '.join(cmd)}" + ("" if ok else f" REASONS {why}"))
    print(line, flush=True)
    log = a.log or os.path.join(repo, "scratch", "launch_guard.log")
    os.makedirs(os.path.dirname(os.path.abspath(log)), exist_ok=True)
    with open(log, "a") as fh:
        fh.write(line + "\n")
    return 0 if ok else 7


def cmd_build(a, cmd):
    repo = toplevel(a.repo or os.path.dirname(os.path.abspath(__file__)))
    cwd = os.path.abspath(a.cwd) if a.cwd else os.getcwd()
    files = []
    for f in [x for x in a.files.split(",") if x]:
        p = f if os.path.isabs(f) else os.path.join(cwd, f)
        if not os.path.isfile(p) or not inside(repo, p):
            print(f"BUILD_STAMP REFUSED: not a file in the repo: {f}", flush=True)
            return 7
        files.append(rel(repo, p))
    if not files or not cmd:
        print("BUILD_STAMP REFUSED: --files and a build command are both required", flush=True)
        return 7
    before = {f: blob(repo, f) for f in files}
    rc = subprocess.run(cmd, cwd=cwd).returncode
    if rc != 0:
        print(f"BUILD_STAMP NOT WRITTEN: build failed (rc {rc})", flush=True)
        return rc
    after = {f: blob(repo, f) for f in files}
    if before != after:
        print(f"BUILD_STAMP REFUSED: sources changed during the build: {[f for f in files if before[f] != after[f]]}",
              flush=True)
        return 7
    prog = a.prog if os.path.isabs(a.prog) else os.path.join(cwd, a.prog)
    if not os.path.isfile(prog):
        print(f"BUILD_STAMP REFUSED: program not found after the build: {a.prog}", flush=True)
        return 7
    dirty = [f for f in files if git(repo, "ls-files", "--error-unmatch", "--", f).returncode != 0
             or git(repo, "diff", "--quiet", "HEAD", "--", f).returncode != 0]
    s = dict(prog=rel(repo, prog), prog_sha256=sha256(prog), files=before, built=f"{datetime.datetime.now():%F %T}",
             head=git(repo, "rev-parse", "HEAD").stdout.strip(), cmd=cmd, dirty_at_build=dirty)
    with open(prog + ".buildstamp", "w") as fh:
        json.dump(s, fh, indent=1)
    print(f"BUILD_STAMP written {rel(repo, prog)}.buildstamp ({len(files)} files"
          + (f"; NOT launchable until rebuilt from committed files: dirty {dirty}" if dirty else "") + ")", flush=True)
    return 0


def main():
    argv = sys.argv[1:]
    if not argv or argv[0] not in ("check", "build"):
        print(__doc__)
        return 2
    sub, rest = argv[0], argv[1:]
    cmd = []
    if "--" in rest:
        i = rest.index("--")
        rest, cmd = rest[:i], rest[i + 1:]
    ap = argparse.ArgumentParser(prog=f"launch_guard.py {sub}")
    ap.add_argument("--repo", default="")
    ap.add_argument("--cwd", default="")
    if sub == "check":
        ap.add_argument("--head", required=True)
        ap.add_argument("--paths", default="")
        ap.add_argument("--code-dirs", default="tools")
        ap.add_argument("--log", default="")
        return cmd_check(ap.parse_args(rest), cmd)
    ap.add_argument("--prog", required=True)
    ap.add_argument("--files", required=True)
    return cmd_build(ap.parse_args(rest), cmd)


if __name__ == "__main__":
    sys.exit(main())
