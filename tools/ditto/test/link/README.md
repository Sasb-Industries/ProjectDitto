# Two-console link tests

`linkemu.c` runs two copies of the built ROM in mGBA's core, joined by its lockstep link cable. `linklib.py` drives them (key presses, plus the in-game test mailbox). Needs `DITTO_TEST_HOOKS`, the built mGBA library (`DITTO_MGBA`, as for the other tests) and Pillow. The program is compiled on first use.

```bash
make modern -j3
export DITTO_MGBA=<mgba>/build/mgba-headless
python3 tools/ditto/test/link/test_trade.py     # trade, both saves reloaded
python3 tools/ditto/test/link/test_battle.py    # single and double to the end, no level limit
python3 tools/ditto/test/link/test_mismatch.py  # different data version refused
python3 tools/ditto/test/link/test_unplug.py    # cable pulled mid-trade and mid-battle
```

Screenshots (both screens side by side) go to `build/ditto-link-test/<name>/`; look at them. `run.py` does not run these. A test leaves `work/linkemu` behind: delete it after changing `linkemu.c`.

Known limit: after the cable is pulled, only the second console shows the "Communication error" screen; the first one waits until it is switched off. Both keep their old Pokémon. Whether real hardware does the same is not known (see `docs/ditto/link_test.md`). Pulling the cable while a trade is saving is not tested.
