#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
mkdir -p .build
if [ -d .tools/browser ]; then export PLAYWRIGHT_BROWSERS_PATH="$PWD/.tools/browser"; fi
runtime="$HOME/.cache/codex-runtimes/codex-primary-runtime/dependencies/node/node_modules"
if [ ! -d "$runtime/playwright" ] && [ -d /usr/lib/chatgpt/resources/cua_node/lib/node_modules/playwright ]; then runtime=/usr/lib/chatgpt/resources/cua_node/lib/node_modules; fi
if [ -d "$runtime/playwright" ]; then export NODE_PATH="$runtime${NODE_PATH:+:$NODE_PATH}"; fi
shell="$PWD/.tools/browser/chromium_headless_shell-1234/chrome-headless-shell-linux64/chrome-headless-shell"
if [ -x "$shell" ]; then export FALLEN_CHROMIUM="${FALLEN_CHROMIUM:-$shell}"; fi
export SDL_AUDIODRIVER=dummy
if [ "${FALLEN_UE_FRAMES:-}" = 1 ]; then node Tests/unreal-frames.cjs; else node Tests/browser.cjs; fi
