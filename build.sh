#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
mkdir -p .build "Das Spiel selbst"
if test -x .tools/cargo/bin/rustc; then
 export RUSTUP_HOME="$PWD/.tools/rustup" CARGO_HOME="$PWD/.tools/cargo"
 export PATH="$CARGO_HOME/bin:$PATH"
fi
rustc --edition 2021 --test "Source Code/story.rs" -o .build/tests
.build/tests
rustc --edition 2021 -O -C panic=abort --crate-type staticlib "Source Code/story.rs" -o .build/story.a
python3 "Source Code/lantern.py"
g++ -std=c++17 -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections -Wall -Wextra "Source Code/main.cpp" .build/story.a $(pkg-config --cflags --libs sdl2 gl glu freetype2 libpng) -ldl -pthread -s -o "Das Spiel selbst/TheFallen"
g++ -std=c++17 -O2 Tests/physics.cpp .build/story.a -o .build/physics
.build/physics
g++ -std=c++17 -O1 Tests/world.cpp -o .build/world-test
.build/world-test
g++ -std=c++17 -O2 Tests/ragdoll.cpp .build/story.a -o .build/ragdoll
.build/ragdoll
"./Das Spiel selbst/TheFallen" --test
g++ -std=c++17 -Wall -Wextra -O2 Tests/range.cpp -o .build/range
.build/range
g++ -std=c++17 -O2 Tests/fleet.cpp .build/story.a -o .build/fleet
.build/fleet
g++ -std=c++17 -O2 Tests/shift.cpp -o .build/shift
.build/shift
