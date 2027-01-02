"""The admin floor of the Communication Center, in the Trainer Tower lobby's pieces.

In a drawing:  rules office
"""
T = "TrainerTower:"
FLOOR = T + "281"
CARPET = "IslandHarbor:281"
# counters, and the walls built like them
COUNTER = {0x011, 0x012, 0x014, 0x015, 0x016, 0x018, 0x021, 0x022, 0x023, 0x024, 0x025, 0x026, 0x027, 0x028,
           0x029, 0x066, 0x069, 0x06A, 0x01C, 0x007, 0x01B, 0x057}
MACHINE = {0x046, 0x047, 0x048, 0x04E, 0x03E, 0x03F, 0x04F, 0x040, 0x041, 0x06B, 0x023, 0x05F, 0x060, 0x06C,
           0x06D, 0x02E, 0x02F, 0x061, 0x062, 0x031, 0x032, 0x042, 0x043, 0x049, 0x04A, 0x030, 0x021, 0x044,
           0x045, 0x033, 0x034, 0x036, 0x037, 0x03A, 0x038, 0x039, 0x03B, 0x03C, 0x03D, 0x035}


def draw(c, words):
    def at(x, y):
        return c.id(x, y) if 0 <= x < c.w and 0 <= y < c.h else None

    def in_machine(x, y):
        return 24 <= x <= 29 and 1 <= y <= 12 and at(x, y) in MACHINE

    def shade(x, y):
        def blocks(i, j):
            return 0 <= i < c.w and 0 <= j < c.h and c.solid(i, j) and at(i, j) != 0x004
        up, left = blocks(x, y - 1), blocks(x - 1, y)
        return T + ("283" if up else "284" if left else "281")

    def counter(x, y):
        def has(i, j):
            return at(i, j) in COUNTER and not in_machine(i, j) and (j < 24) == (y < 24)
        sides = "".join(d for d, i, j in (("n", x, y - 1), ("e", x + 1, y), ("s", x, y + 1), ("w", x - 1, y))
                        if has(i, j))
        return f"z.c_{sides or 'o'}"

    def cell(x, y):
        m = c.id(x, y)
        office = y >= 24
        if m == 0x000:
            return "B:008"
        if in_machine(x, y):
            under = FLOOR if y >= 3 else T + "291"
            return f"{under}+z.machine_{x - 24}{y - 1}"
        if m in (0x02A, 0x02B, 0x02C, 0x02D):
            return f"z.window_{(x - 12) % 2}{y}"
        if m == 0x050:
            return "z.pane"
        if m in (0x051, 0x052, 0x053):
            return T + "291" if not office or x >= 2 else T + "291"
        if m in (0x001, 0x01F):
            return CARPET if office else shade(x, y)
        if m == 0x05E:
            return CARPET
        if m == 0x004:
            return shade(x, y) if not c.solid(x, y) else T + "283"
        if m in (0x017, 0x019):                          # the two capsule machines in the back room
            a, b = ("2BD", "2BE") if m == 0x017 else ("2C5", "2C6")
            return f"q({T}{a},{T}{b},{T}{a},{T}{b})"
        if m == 0x01E:
            return T + "2F0"
        if m in (0x020, 0x01D):
            return FLOOR + ("+z.arrow_down" if m == 0x020 else "+z.arrow_up")
        if m in (0x067, 0x068):                          # the board over the back room
            return T + ("2D8" if m == 0x067 else "2D9")
        if m == 0x002:
            return "z.door"
        if m == 0x035:
            return T + "2F0"
        if m == 0x003:
            return T + "291"
        if m == 0x006:
            return T + "2BF"
        if m in (0x008, 0x009):                          # the healing machine of the front desk
            return T + ("2BD" if m == 0x008 else "2BE")
        if m in (0x00A, 0x00B):
            return T + ("2C5" if m == 0x00A else "2C6")
        if m in (0x00C, 0x00D):
            return T + ("2D8" if m == 0x00C else "2D9")
        if m == 0x00E:
            return T + "2C7"
        if m in (0x01A,):
            return T + "291"
        if m == 0x00F:
            return T + "2C2"
        if m == 0x010:
            return T + "2F0"
        if m == 0x013:
            return shade(x, y) + "+z.sign"
        if m == 0x04D:
            return FLOOR + ("+z.sofa_w" if at(x + 1, y) == 0x04D and x % 4 == 2 else "+z.sofa_e")
        if m in (0x063,):
            return T + "2D5"
        if m in (0x064, 0x065):
            return T + "2DD"
        if m == 0x054:
            return T + "2DD"
        if m in (0x055, 0x056):
            return T + ("2D5" if m == 0x055 else "2DD")
        if m == 0x058:
            return CARPET + "+z.desk_00"
        if m == 0x05B:
            return CARPET + "+z.desk_10"
        if m in (0x059, 0x05A, 0x05C, 0x05D):
            return CARPET
        if m == 0x04B:
            return FLOOR + "+h.down"
        if m == 0x04C:
            return (CARPET if office else FLOOR) + ("+matl/u" if at(x + 1, y) == 0x04C else "+matr/u")
        if m in COUNTER:
            return counter(x, y)
        raise SystemExit(f"rules_office: {c.name} ({x},{y}): Crystal {m:03X}")

    return [cell(x, y) for y in range(c.h) for x in range(c.w)], ["B:008"] * 4
