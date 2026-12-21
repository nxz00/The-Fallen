#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
mkdir -p .build
if [ -d .tools/browser ]; then export PLAYWRIGHT_BROWSERS_PATH="$PWD/.tools/browser"; fi
runtime="$HOME/.cache/codex-runtimes/codex-primary-runtime/dependencies/node/node_modules"
if [ -d "$runtime/playwright" ]; then export NODE_PATH="$runtime${NODE_PATH:+:$NODE_PATH}"; fi
export SDL_AUDIODRIVER=dummy
node Tests/browser.cjs
