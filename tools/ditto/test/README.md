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

- `DITTO_TEST_HOOKS` in `include/config.h` compiles a small mailbox into the game (`gDittoTest`, in `src/overworld.c`). It does nothing unless an emulator script writes a magic value into it. Comment the define out for a release build.
- `lib.lua` is the test library: `newgame()`, `warp()`, `setflag()`, `giveitem()`, `givemon()`, `flag()`, `step()`, `walk()`, `go()` (path planning), `interact()`, `dismiss()`, `shot()`, `expect()`.
- `helpers/*.lua` are loaded after `lib.lua`, for helpers shared by several tests.
- `tests/*.lua` each call `test(function() ... end)`. Game constants are written as `C.NAME` (`C.MAP_ROUTE118`, `C.FLAG_BADGE05_GET`, `C.ITEM_HM11`, `C.SPECIES_RHYDON`, `C.MOVE_SURF`); `run.py` resolves them from the game's own headers.

## Limits

- `newgame()` skips the intro, so the intro, the truck and the first rival scenes are not covered.
- `go()` knows only collision and water. It learns about NPCs and ledges by bumping into them.
- There is no helper for battles yet.
