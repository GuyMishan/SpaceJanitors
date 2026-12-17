#!/usr/bin/env bash
# Portable preflight only: this does not build or run Unreal Engine.
set -euo pipefail
export LC_ALL=C
cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.."

usage() {
    cat <<'USAGE'
Usage: bash Tests/validate_cloud.sh [--ubsan]
  --ubsan  Also build and execute every portable test with UndefinedBehaviorSanitizer.
Environment: CXX (defaults to g++), PYTHON (defaults to python3).
Requires a Git checkout, Bash, Python 3 and a C++17 compiler.
This workflow does not build Unreal, execute its editor scripts, or validate networking.
USAGE
}

sanitize=0
while (( $# > 0 )); do
    case "$1" in
        --ubsan) sanitize=1 ;;
        -h|--help) usage; exit 0 ;;
        *) printf 'Unknown option: %s\n' "$1" >&2; usage >&2; exit 2 ;;
    esac
    shift
done

cxx="${CXX:-g++}"
python="${PYTHON:-python3}"
for tool in "$cxx" "$python" git bash; do
    command -v "$tool" >/dev/null || {
        printf 'Required tool not found: %s\n' "$tool" >&2
        exit 1
    }
done
git rev-parse --is-inside-work-tree >/dev/null
tmp="$(mktemp -d "${TMPDIR:-/tmp}/sj-cloud-validation.XXXXXX")"
# Never emit compiled test programs, caches, or temporary data into the repository.
trap 'rm -rf -- "$tmp"' EXIT
trap 'exit 129' HUP
trap 'exit 130' INT
trap 'exit 143' TERM

printf '\n== Git whitespace (staged and unstaged tracked changes) ==\n'
git diff --check HEAD --

printf '\n== Script syntax and Unreal project descriptor ==\n'
"$python" - <<'PY'
import json
import os
from pathlib import Path
import subprocess


def reject_duplicates(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f"Duplicate JSON key: {key}")
        result[key] = value
    return result

# Include newly created non-ignored files so proposed files receive checks before staging.
def git_paths(*args):
    return {
        Path(os.fsdecode(entry))
        for entry in subprocess.check_output(
            ["git", "ls-files", "-z", *args]
        ).split(b"\0")
        if entry
    }

paths = git_paths("--cached", "--others", "--exclude-standard")
untracked = git_paths("--others", "--exclude-standard")
py_count = sh_count = 0
for path in sorted(paths):
    # Deleted tracked files are intentionally absent; Git diff already covers removals.
    if not path.is_file():
        continue
    if path.suffix == ".py":
        # compile() parses Python without imports or a repository __pycache__.
        compile(path.read_bytes(), str(path), "exec")
        print(f"Python syntax: {path}")
        py_count += 1
    elif path.suffix == ".sh":
        subprocess.run(["bash", "-n", str(path)], check=True)
        print(f"Bash syntax: {path}")
        sh_count += 1

    # Git's no-index check reports clean differences as exit 1, bad whitespace as 3.
    # Apply only to source/text additions; skip generated binary or unknown files.
    if path in untracked and (
        path.suffix in {".c", ".cc", ".cpp", ".h", ".hpp", ".cs", ".ini", ".json",
                        ".md", ".py", ".sh", ".txt", ".uproject", ".uplugin", ".yaml", ".yml"}
        or path.name in {".gitignore", ".gitattributes"}
    ):
        result = subprocess.run(
            ["git", "diff", "--no-index", "--check", "--", os.devnull, str(path)],
            capture_output=True, text=True, check=False,
        )
        if result.returncode not in (0, 1) or result.stdout or result.stderr:
            raise RuntimeError(f"Whitespace check failed: {path}\n{result.stdout}{result.stderr}")

project_path = Path("SpaceJanitors.uproject")
def reject_constant(value):
    raise ValueError(f"Invalid JSON numeric constant: {value}")


project = json.loads(
    project_path.read_text(encoding="utf-8"),
    object_pairs_hook=reject_duplicates,
    parse_constant=reject_constant,
)
if not isinstance(project, dict) or type(project.get("FileVersion")) is not int:
    raise ValueError("Unreal project must contain an integer FileVersion")
if project["FileVersion"] < 1:
    raise ValueError("Unreal project FileVersion must be positive")
if not isinstance(project.get("EngineAssociation"), str) or not project["EngineAssociation"]:
    raise ValueError("Unreal project must contain a non-empty EngineAssociation")
modules = project.get("Modules")
if not isinstance(modules, list) or not all(isinstance(module, dict) for module in modules):
    raise ValueError("Unreal project Modules must be a list of objects")
names = [module.get("Name") for module in modules]
if any(not isinstance(name, str) or not name for name in names) or len(set(names)) != len(names):
    raise ValueError("Module names must be non-empty and unique")
if not any(module.get("Name") == "SpaceJanitors" and module.get("Type") == "Runtime" for module in modules):
    raise ValueError("Missing SpaceJanitors runtime module")
print(f"Project descriptor: {project_path} (EngineAssociation {project['EngineAssociation']})")
print(f"Checked {py_count} Python and {sh_count} Bash scripts")
PY

printf '\n== Portable C++17 tests (strict warnings, assertions enabled) ==\n'
shopt -s nullglob
tests=(Tests/*_test.cpp)
if (( ${#tests[@]} == 0 )); then
    printf 'No portable *_test.cpp files found.\n' >&2
    exit 1
fi

common_flags=(-std=c++17 -Wall -Wextra -Werror -pedantic -UNDEBUG -ISource/SpaceJanitors/Public)
for test in "${tests[@]}"; do
    name="$(basename -- "$test" .cpp)"
    printf '\n-- %s\n' "$test"
    "$cxx" "${common_flags[@]}" "$test" -o "$tmp/$name.exe"
    "$tmp/$name.exe"
done

if (( sanitize != 0 )); then
    printf '\n== Portable C++17 tests (UBSan) ==\n'
    for test in "${tests[@]}"; do
        name="$(basename -- "$test" .cpp)"
        printf '\n-- %s\n' "$test"
        "$cxx" "${common_flags[@]}" -fsanitize=undefined -fno-sanitize-recover=all \
            "$test" -o "$tmp/$name-ubsan.exe"
        "$tmp/$name-ubsan.exe"
    done
fi

printf '\nCloud validation passed: %s portable C++ test suite(s); UBSan=%s.\n' "${#tests[@]}" "$sanitize"
printf 'Unreal compilation, editor execution, multiplayer, and gameplay remain UNVERIFIED.\n'
