"""Drive two linked copies of the game (linkemu.c). See README.md."""
import os
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
import run as runner  # noqa: E402  (constants and symbols, as the other tests get them)

REPO = runner.REPO
MGBA_SRC = runner.MGBA.parent.parent  # .../mgba/build/mgba-headless -> .../mgba
MAGIC = 0xD1770E57
CMD = {"SET_FLAG": 1, "SET_VAR": 3, "GIVE_ITEM": 4, "GIVE_MON": 5, "WARP": 6, "GET_FLAG": 8, "LEVEL_CAP": 18, "NEW_GAME": 0xFF}
KEY = {"A": 1, "B": 2, "SELECT": 4, "START": 8, "RIGHT": 16, "LEFT": 32, "UP": 64, "DOWN": 128}
EXTRA_SYMBOLS = ["gPlayerParty", "gEnemyParty", "gBattleTypeFlags", "gBattleOutcome", "gLinkPlayers", "gSaveBlock2Ptr",
                 "gSpecialVar_Result", "gLinkType", "gBattleMons"]


def build(out):
    """Compile linkemu.c against the built mGBA library."""
    build_dir = MGBA_SRC / "build"
    ninja = (build_dir / "build.ninja").read_text().split("headless-main.c.o:", 1)[1]
    defines = ninja.split("DEFINES = ", 1)[1].split("\n", 1)[0].replace('\\"', '"').split()
    subprocess.run(["cc", "-O2", "-w", *defines, f"-I{build_dir}/include", f"-I{MGBA_SRC}/include", f"-I{MGBA_SRC}/src",
                    HERE / "linkemu.c", f"-L{build_dir}", "-lmgba", f"-Wl,-rpath,{build_dir}", "-o", out], check=True)


def symbol_table():
    out = subprocess.run([runner.NM, runner.ELF], capture_output=True, text=True, check=True).stdout
    return {l.split()[2]: int(l.split()[0], 16) for l in out.splitlines() if len(l.split()) == 3}


def C(*names):
    """The game's own constants: C("MAP_X") -> int, or several -> a list."""
    values = runner.constants(set(names))
    out = [int(values[n]) for n in names]
    return out[0] if len(out) == 1 else out


def edit_mon(raw, nickname=None, kurt_ball=None, met_location=None, fateful=None):
    """Change fields of a struct Pokemon, keeping its checksum and encryption right."""
    personality = int.from_bytes(raw[0:4], "little")
    key = personality ^ int.from_bytes(raw[4:8], "little")
    words = bytearray(b"".join((int.from_bytes(raw[32 + i:36 + i], "little") ^ key).to_bytes(4, "little")
                               for i in range(0, 48, 4)))
    order = ORDERS[personality % 24]
    g, m = 12 * order.index("G"), 12 * order.index("M")
    if kurt_ball is not None:
        words[g + 10] = (words[g + 10] & ~7) | kurt_ball
    if met_location is not None:
        words[m + 1] = met_location
    if fateful is not None:
        words[m + 11] = (words[m + 11] & 0x7F) | (fateful << 7)
    new = bytearray(raw)
    if nickname is not None:
        name = [0xBB + ord(c) - ord("A") for c in nickname] + [0xFF] * 10
        new[8:18] = bytes(name[:10])
    new[28:30] = (sum(int.from_bytes(words[i:i + 2], "little") for i in range(0, 48, 2)) & 0xFFFF).to_bytes(2, "little")
    new[32:80] = b"".join((int.from_bytes(words[i:i + 4], "little") ^ key).to_bytes(4, "little") for i in range(0, 48, 4))
    return bytes(new)


class Link:
    def __init__(self, work, shots, roms=None, saves=None):
        self.work, self.shots = Path(work), Path(shots)
        self.work.mkdir(parents=True, exist_ok=True)
        self.shots.mkdir(parents=True, exist_ok=True)
        exe = self.work / "linkemu"
        if not exe.exists():
            build(exe)
        self.sym = symbol_table()
        args = []
        for p in (0, 1):
            rom = self.work / f"game{p}.gba"
            shutil.copyfile((roms or [runner.ROM, runner.ROM])[p], rom)
            save = self.work / f"game{p}.sav"
            if not saves:
                save.unlink(missing_ok=True)
            args += [rom, saves[p] if saves else save]
        self.proc = subprocess.Popen([exe, *map(str, args)], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
        self.failures = 0

    def close(self):
        if self.proc.poll() is None:
            self.proc.stdin.write("quit\n")
            self.proc.stdin.flush()
            self.proc.wait(timeout=30)

    def send(self, line):
        self.proc.stdin.write(line + "\n")
        self.proc.stdin.flush()
        reply = self.proc.stdout.readline().strip()
        if reply in ("", "deadlock", "unknown command"):
            raise RuntimeError(f"linkemu: {line!r} -> {reply or 'no reply'}")
        return reply

    def run(self, frames):
        self.send(f"run {frames}")

    def read(self, p, addr, n):
        return bytes.fromhex(self.send(f"read {p} {addr} {n}"))

    def u(self, p, addr, size=4):
        return int.from_bytes(self.read(p, addr, size), "little")

    def write(self, p, addr, data):
        self.send(f"write {p} {addr} {data.hex()}")

    def shot(self, name, players=(0, 1)):
        """Save the screens side by side as <name>.png."""
        from PIL import Image
        images = []
        for p in players:
            ppm = self.work / f"shot{p}.ppm"
            self.send(f"shot {p} {ppm}")
            images.append(Image.open(ppm).convert("RGB"))
        sheet = Image.new("RGB", (244 * len(images) - 4, 160), (255, 0, 255))
        for i, image in enumerate(images):
            sheet.paste(image, (244 * i, 0))
        sheet.save(self.shots / f"{name}.png")

    def hold(self, keys, players=(0, 1), frames=4, gap=2):
        for p in players:
            self.send(f"keys {p} {KEY[keys]}")
        self.run(frames)
        for p in players:
            self.send(f"keys {p} 0")
        self.run(gap)

    def press(self, key, players=(0, 1), times=1, gap=30):
        for _ in range(times):
            self.hold(key, players, 4, gap)

    # --- the test mailbox (src/overworld.c), as lib.lua uses it
    def cmd(self, p, name, *args):
        mb = self.sym["gDittoTest"]
        data = b"".join((args[i] if i < len(args) else 0).to_bytes(2, "little") for i in range(6))
        self.write(p, mb + 8, data)
        self.write(p, mb, MAGIC.to_bytes(4, "little"))
        self.write(p, mb + 4, CMD[name].to_bytes(2, "little"))
        for _ in range(1800):
            if self.u(p, mb + 4, 2) == 0:
                return self.u(p, mb + 10, 2)
            self.run(1)
        raise RuntimeError(f"console {p}: mailbox command {name} was never taken")

    def newgame(self):
        mb = self.sym["gDittoTest"]
        done = [False, False]
        for _ in range(1500):
            for p in (0, 1):
                if done[p]:
                    continue
                if self.u(p, mb) != MAGIC:
                    self.write(p, mb, MAGIC.to_bytes(4, "little"))
                    self.write(p, mb + 4, CMD["NEW_GAME"].to_bytes(2, "little"))
                elif self.u(p, mb + 4, 2) == 0:
                    done[p] = True
            if all(done):
                self.run(120)
                return
            self.run(1)
        raise RuntimeError("the games never started")

    def set_name(self, p, name, trainer_id):
        charmap = {chr(ord("A") + i): 0xBB + i for i in range(26)}
        sb = self.u(p, self.sym["gSaveBlock2Ptr"])
        self.write(p, sb, bytes([charmap[c] for c in name] + [0xFF]))
        self.write(p, sb + 0xA, trainer_id.to_bytes(4, "little"))

    def map(self, p):
        sb = self.u(p, self.sym["gSaveBlock1Ptr"])
        group, num = self.read(p, sb + 4, 2)
        return group << 8 | num

    def pos(self, p):
        sb = self.u(p, self.sym["gSaveBlock1Ptr"])
        return self.u(p, sb, 2), self.u(p, sb + 2, 2)

    def link_pos(self, p):
        """The tile of console p's own player in a link room (the camera stays put there)."""
        me = self.u(p, self.sym["gLinkPlayerObjectEvents"] + 4 * self.u(p, self.sym["gLocalLinkPlayerId"], 1) + 2, 1)
        obj = self.sym["gObjectEvents"] + 0x24 * me
        return self.u(p, obj + 0x10, 2) - 7, self.u(p, obj + 0x12, 2) - 7

    def warp(self, p, map_const, x, y):
        self.cmd(p, "WARP", map_const >> 8, map_const & 0xFF, x, y)
        for _ in range(600):
            if self.map(p) == map_const:
                self.run(100)
                return
            self.run(1)
        raise RuntimeError(f"console {p}: warp never arrived")

    def party(self, p, sym="gPlayerParty"):
        base = self.sym[sym]
        return [decode_mon(self.read(p, base + 100 * i, 100)) for i in range(6)]

    def edit(self, p, slot, **fields):
        addr = self.sym["gPlayerParty"] + 100 * slot
        self.write(p, addr, edit_mon(self.read(p, addr, 100), **fields))

    def expect(self, condition, what):
        print(("PASS " if condition else "FAIL ") + what, flush=True)
        self.failures += not condition
        return condition


ORDERS = ["GAEM", "GAME", "GEAM", "GEMA", "GMAE", "GMEA", "AGEM", "AGME", "AEGM", "AEMG", "AMGE", "AMEG",
          "EGAM", "EGMA", "EAGM", "EAMG", "EMGA", "EMAG", "MGAE", "MGEA", "MAGE", "MAEG", "MEGA", "MEAG"]


def decode_mon(raw):
    """A struct Pokemon (100 bytes) into the fields a trade must keep."""
    personality = int.from_bytes(raw[0:4], "little")
    ot = int.from_bytes(raw[4:8], "little")
    key = personality ^ ot
    words = b"".join((int.from_bytes(raw[32 + i:36 + i], "little") ^ key).to_bytes(4, "little") for i in range(0, 48, 4))
    sub = {c: words[12 * i:12 * i + 12] for i, c in enumerate(ORDERS[personality % 24])}
    g, m = sub["G"], sub["M"]
    origins = int.from_bytes(m[2:4], "little")
    ribbons = int.from_bytes(m[8:12], "little")
    return {
        "species": int.from_bytes(g[0:2], "little"),
        "nickname": raw[8:18].hex(),
        "otName": raw[20:27].hex(),
        "otId": ot,
        "personality": personality,
        "kurtBall": int.from_bytes(g[10:12], "little") & 7,
        "metLocation": m[1],
        "metLevel": origins & 0x7F,
        "ball": (origins >> 11) & 15,
        "fateful": ribbons >> 31,
        "level": raw[84],
        "hp": int.from_bytes(raw[86:88], "little"),
        "maxHp": int.from_bytes(raw[88:90], "little"),
    }


# Where to stand to talk to the cable counter upstairs (Hoenn, Kanto, Sevii), and
# downstairs in Johto.
UPSTAIRS = (10, 4)
JOHTO = (8, 3)


def setup(L, centers, parties, names=("ANN", "BOB")):
    """Two new games with the given parties, each standing at its own cable counter.
    centers: one (map constant, (x, y)) per console."""
    L.newgame()
    pokedex = C("FLAG_SYS_POKEDEX_GET")
    for p, name in enumerate(names):
        L.set_name(p, name, 0x1000 + p * 0x111)
        # MID text (new games start on FAST): the key presses here are timed for it
        options = L.u(p, L.sym["gSaveBlock2Ptr"]) + 0x14
        L.write(p, options, bytes([L.u(p, options, 1) & ~7 | 1]))
        L.cmd(p, "SET_FLAG", pokedex)
        for mon in parties[p]:
            L.cmd(p, "GIVE_MON", *mon)
        center, (x, y) = centers[p]
        L.warp(p, center, x, y)
    L.hold("UP", frames=2, gap=20)


def talk(L, tag):
    """Talk to the attendant up to the first menu."""
    L.press("A", gap=100)
    L.press("A", gap=120)
    L.shot(f"{tag}_menu")


def save_and_wait(L, tag):
    """Answer the save questions; both then wait for the link."""
    L.press("A", gap=100)
    L.press("A", gap=100)
    L.press("A", gap=400)
    L.shot(f"{tag}_saving")


def confirm(L, tag):
    """The first console confirms the players until both have the link."""
    L.run(300)
    for _ in range(12):
        L.hold("A", players=(0,), frames=6, gap=150)
        if all(L.u(p, L.sym["gReceivedRemoteLinkPlayers"], 1) for p in (0, 1)):
            return True
        if L.u(1, L.sym["gLinkType"], 2) == 0:
            break
    L.shot(f"{tag}_noconfirm")
    return False


def walk(L, p, direction, to, tries=12):
    """Step console p in a link room until it stands on tile `to`."""
    for _ in range(tries):
        if L.link_pos(p) == to:
            return True
        L.hold(direction, players=(p,), frames=12, gap=40)
    return L.link_pos(p) == to


def enter_trade_menu(L, tag):
    """From two games at the counter to the trade screen."""
    talk(L, tag)
    L.press("A", gap=150)
    save_and_wait(L, tag)
    confirm(L, tag)
    L.run(900)
    for direction, a, b in (("UP", (5, 7), (6, 7)), ("LEFT", (4, 7), (7, 7)), ("UP", (4, 5), (7, 5))):
        second = {"LEFT": "RIGHT"}.get(direction, direction)
        walk(L, 0, direction, a)
        walk(L, 1, second, b)
    L.press("A", gap=300)
    L.run(600)


def leave_trade_room(L, tag):
    """Both walk from their chairs to the door and end the link."""
    for direction0, direction1, a, b in (("DOWN", "DOWN", (4, 7), (7, 7)), ("RIGHT", "LEFT", (5, 7), (6, 7)),
                                         ("DOWN", "DOWN", (5, 8), (6, 8))):
        walk(L, 0, direction0, a)
        walk(L, 1, direction1, b)
    for _ in range(2):
        L.hold("DOWN", frames=12, gap=60)
    L.run(200)
    L.shot(f"{tag}_leave")
    L.press("A", gap=300)
    L.run(1200)
    L.shot(f"{tag}_home")


def reload_saves(L):
    """Power both off and on and choose CONTINUE."""
    for p in (0, 1):
        L.send(f"reset {p}")
    L.run(200)
    for _ in range(12):
        L.press("A", gap=120)
    L.run(300)


def owned(L, p, national_number):
    sb = L.u(p, L.sym["gSaveBlock2Ptr"])
    bit = national_number - 1
    return bool(L.u(p, sb + 0x28 + bit // 8, 1) >> (bit % 8) & 1)


def start(name):
    """A Link with its files under build/ditto-link-test/<name>/."""
    out = REPO / "build/ditto-link-test" / name
    return Link(out / "work", out)


def finish(L):
    L.close()
    print(f"{L.failures} failures; screenshots in {L.shots}")
    sys.exit(1 if L.failures else 0)


def choose_colosseum(L, tag, double=False, players=(0, 1)):
    """From the first menu: COLOSSEUM and the battle mode. The save question follows."""
    L.press("A", players=players, gap=400)
    L.press("DOWN", players=players, gap=30)
    L.press("A", players=players, gap=200)
    if double:
        L.press("DOWN", players=players, gap=30)
    L.press("A", players=players, gap=200)
    L.shot(f"{tag}_mode")


def enter_battle(L, tag):
    """From the Colosseum floor onto the two spots."""
    L.run(900)
    for direction0, direction1, a, b in (("UP", "UP", (6, 7), (7, 7)), ("LEFT", "RIGHT", (3, 7), (10, 7)),
                                         ("UP", "UP", (3, 5), (10, 5))):
        walk(L, 0, direction0, a)
        walk(L, 1, direction1, b)
    L.shot(f"{tag}_spots")
    L.press("A", gap=300)


def leave_colosseum(L, tag):
    """Both walk from their battle spots to the door and end the link."""
    for direction0, direction1, a, b in (("DOWN", "DOWN", (3, 7), (10, 7)), ("RIGHT", "LEFT", (6, 7), (7, 7)),
                                         ("DOWN", "DOWN", (6, 8), (7, 8))):
        walk(L, 0, direction0, a)
        walk(L, 1, direction1, b)
    for _ in range(2):
        L.hold("DOWN", frames=12, gap=60)
    L.run(200)
    L.shot(f"{tag}_leave")
    L.press("A", gap=300)
    L.run(1200)
    L.shot(f"{tag}_home")
