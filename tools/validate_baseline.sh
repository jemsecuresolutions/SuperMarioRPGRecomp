#!/usr/bin/env bash
# Build and validate a local checkout. Requires a legally obtained ROM and SDL development libraries.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
rom=${1:?Usage: bash tools/validate_baseline.sh /path/to/smrpg.sfc}
rom=$(realpath "$rom")
expected=740646f3535bfb365ca44e70d46ab433467b142bd84010393070bd0b141af853
verify() { [[ "$(sha256sum "$1" | cut -d ' ' -f1)" == "$expected" ]] || { echo "ROM hash mismatch" >&2; exit 1; }; }
verify "$rom"
for cmd in git cmake ninja gcc python3; do command -v "$cmd" >/dev/null || { echo "Missing dependency: $cmd" >&2; exit 1; }; done
git submodule update --init --recursive
git check-ignore -q smrpg.sfc || { echo "ROM must be ignored" >&2; exit 1; }
if git ls-files --error-unmatch smrpg.sfc >/dev/null 2>&1; then echo "ROM is tracked; stopping" >&2; exit 1; fi
if [[ ! -e smrpg.sfc ]]; then cp -- "$rom" smrpg.sfc; fi
verify smrpg.sfc
logs=build-baseline/logs
mkdir -p "$logs"
{ git rev-parse HEAD; git submodule status --recursive; cmake --version; gcc --version; } > "$logs/environment.txt"
python3 -m unittest discover -s tests -p 'test_*.py' 2>&1 | tee "$logs/python-tests.log"
bash tools/regen.sh 2>&1 | tee "$logs/regen.log"
cmake -S . -B build-baseline -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DBUILD_TESTING=ON -DSNESRECOMP_SDL_BACKEND="${SDL_BACKEND:-SDL3}" 2>&1 | tee "$logs/configure.log"
cmake --build build-baseline --target SuperMarioRPGSNESRecomp SuperMarioRPGSNESRecompHeadless smrpg_renderer_test smrpg_clay_test 2>&1 | tee "$logs/build.log"
ctest --test-dir build-baseline --output-on-failure 2>&1 | tee "$logs/renderer-tests.log"
headless=./build-baseline/SuperMarioRPGSNESRecompHeadless
[[ -f "$headless" ]] || headless="$headless.exe"
"$headless" smrpg.sfc 36000 2>&1 | tee "$logs/headless.log"
echo "Baseline validation passed. Logs are in $logs; inspect for private paths before sharing."
