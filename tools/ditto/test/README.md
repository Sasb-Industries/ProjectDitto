# In-game tests

These tests play the built ROM in a headless emulator: they start a game, set flags, warp, press buttons, read the player's position and save screenshots. A full run takes seconds.

```bash
make modern -j$(sysctl -n hw.ncpu)
python3 tools/ditto/test/run.py            # every test
python3 tools/ditto/test/run.py dig storm  # tests whose file name contains a word
```

Screenshots go to `build/ditto-test/` (not committed). Look at them: a passing assertion does not show that the screen looks right.

## Setup

The tests need `mgba-headless` built from mGBA's source with Lua scripting. The mGBA app does not include it.

```bash
brew install lua cmake ninja
git clone --depth 1 https://github.com/mgba-emu/mgba.git ../.ditto-tools/mgba
cd ../.ditto-tools/mgba
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_HEADLESS=ON -DBUILD_QT=OFF -DBUILD_SDL=OFF -DUSE_FFMPEG=OFF -DUSE_DISCORD_RPC=OFF -DCMAKE_POLICY_VERSION_MINIMUM=3.5
ninja -C build
```

One local patch is needed before building, or screenshots come out empty: in `src/platform/headless-main.c`, right after `core->init(core);`, add

```c
{
	unsigned vw, vh;
	core->baseVideoSize(core, &vw, &vh);
	core->setVideoBuffer(core, calloc(vw * vh, sizeof(mColor)), vw);
}
```

`run.py` looks for the binary at `../.ditto-tools/mgba/build/mgba-headless` beside the repo, or at `$DITTO_MGBA`.

## How it works

- `DITTO_TEST_HOOKS` in `include/config.h` compiles a small mailbox into the game (`gDittoTest`, in `src/overworld.c`). It does nothing unless an emulator script writes a magic value into it. `make release` leaves it out.
- `lib.lua` is the test library: `newgame()`, `warp()`, `setflag()`, `giveitem()`, `givemon()`, `flag()`, `step()`, `walk()`, `go()` (path planning), `interact()`, `dismiss()`, `shot()`, `expect()`.
- `helpers/*.lua` are loaded after `lib.lua`, for helpers shared by several tests.
- `tests/*.lua` each call `test(function() ... end)`. Game constants are written as `C.NAME` (`C.MAP_ROUTE118`, `C.FLAG_BADGE05_GET`, `C.ITEM_HM11`, `C.SPECIES_RHYDON`, `C.MOVE_SURF`); `run.py` resolves them from the game's own headers.

## The player's build

`make release` builds `pokeemerald_release.gba` without the hooks, so the tests above cannot drive it. A separate runner plays it with button presses and memory reads only (new game, clock, first battle, save, soft reset, continue, midnight on the real clock, a flat clock battery):

```bash
make release -j3
python3 tools/ditto/test/release/run_release.py   # about 2 minutes; screenshots in build/ditto-test-release/
```

It has not been run on real hardware. Removing the clock chip altogether could not be emulated.

## Text speed

The game starts on FAST text; `newgame()` sets MID, which the tests are timed for. `kqol_speed` checks the default.

## Level cap

The badge level cap (disobedience, `src/battle_util.c`) is off in a game started by `newgame()`, so tests can fight with level 100 Pokémon. `kcapOn()` (`helpers/kcap.lua`) turns it on.

## Writing tests

- One `test()` call per file. Two in one file run at the same time and corrupt each other.
- Every file in `helpers/` is loaded into every test as globals, so helper names must be unique across files. Check the other helper files before naming one.
- `run.py` resolves only constants written literally as `C.NAME` in a test or helper. A name built at run time (`C["FLAG_X_" .. i]`) is nil, and `setflag(nil)` silently does nothing: write each constant out.
- `dismiss()` presses B, which answers NO at a yes/no box. To answer YES, wait for the box (text prints slowly; allow about 170 frames) and press A.
- `run.py -v` prints every log line; without it only failures print.
- From a git worktree, set `DITTO_MGBA` to the emulator's full path.
- The region helper files have more than `lib.lua` does: surfing, waterfalls, party-menu field moves, item counts, battle escape, and path planning across land and water.

## Limits

- `newgame()` skips the intro, so the intro, the truck and the first rival scenes are not covered.
- `go()` knows only collision and water. It learns about NPCs and ledges by bumping into them.
- There is no helper for battles yet.
