#!/bin/bash
#
# Builds the WebAssembly version of PreDickAdvocaTor,
# used by the 'Run' page of the website.
#
# Needs Emscripten (em++) to be installed.
#
# Usage, from the root of this repository:
#
#   ./scripts/build_wasm.sh
#
# Used by .github/workflows/create_zensical_website.yaml
#
set -e

if [[ "$PWD" =~ scripts$ ]]; then
  echo "FATAL ERROR: please run the script from the project root, like this:"
  echo " "
  echo "  ./scripts/build_wasm.sh"
  exit 42
fi

mkdir -p docs/app

em++ \
  -std=c++14 -O2 -I. \
  wasm/predickadvocator_wasm.cpp \
  predickadvocatormaindialog.cpp \
  -sMODULARIZE=1 \
  -sEXPORT_NAME=createPreDickAdvocaTor \
  -sEXPORTED_FUNCTIONS=_predickadvocator_set_seed,_predickadvocator_get_n_teams,_predickadvocator_get_team_name,_predickadvocator_get_score \
  -sEXPORTED_RUNTIME_METHODS=cwrap \
  -o docs/app/predickadvocator.js

echo "Created docs/app/predickadvocator.js and docs/app/predickadvocator.wasm"
