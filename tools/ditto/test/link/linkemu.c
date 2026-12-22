/* Project Ditto: two copies of the game in mGBA, joined by its lockstep link
 * cable. One thread; commands come on stdin, one per line, and every command is
 * answered with one line on stdout. Built by link.py (see README.md).
 *
 *   run N             run until both consoles have drawn N more frames
 *   keys P MASK       hold these buttons on console P (0 or 1)
 *   read P ADDR LEN   hex bytes from P's memory
 *   write P ADDR HEX  write bytes into P's memory
 *   shot P PATH       P's screen as a PPM file
 *   plug / unplug     the link cable
 *   reset P           power P off and on (its save file is kept)
 *   quit
 */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <mgba/core/config.h>
#include <mgba/core/core.h>
#include <mgba/core/lockstep.h>
#include <mgba/core/log.h>
#include <mgba/gba/interface.h>
#include <mgba/internal/gba/sio/lockstep.h>
#include <mgba-util/vfs.h>

struct Console {
	struct mLockstepUser user; /* must be first */
	struct mCore* core;
	struct GBASIOLockstepDriver driver;
	int id;
	int asleep;
	mColor video[GBA_VIDEO_HORIZONTAL_PIXELS * GBA_VIDEO_VERTICAL_PIXELS];
};

static struct GBASIOLockstepCoordinator coordinator;
static struct Console consoles[2];
static int plugged;

static void noLog(struct mLogger* l, int category, enum mLogLevel level, const char* format, va_list args) {
	(void) l; (void) category; (void) level; (void) format; (void) args;
}
static struct mLogger logger = { .log = noLog };

static void sleepConsole(struct mLockstepUser* user) { ((struct Console*) user)->asleep = 1; }
static void wakeConsole(struct mLockstepUser* user) { ((struct Console*) user)->asleep = 0; }
static int requestedId(struct mLockstepUser* user) { return ((struct Console*) user)->id; }

static void plug(void) {
	int i;
	if (plugged) {
		return;
	}
	GBASIOLockstepCoordinatorInit(&coordinator);
	for (i = 0; i < 2; ++i) {
		struct Console* c = &consoles[i];
		GBASIOLockstepDriverCreate(&c->driver, &c->user);
		GBASIOLockstepCoordinatorAttach(&coordinator, &c->driver);
		c->core->setPeripheral(c->core, mPERIPH_GBA_LINK_PORT, &c->driver.d);
	}
	plugged = 1;
}

static void unplug(void) {
	int i;
	if (!plugged) {
		return;
	}
	for (i = 1; i >= 0; --i) {
		struct Console* c = &consoles[i];
		c->core->setPeripheral(c->core, mPERIPH_GBA_LINK_PORT, NULL);
		GBASIOLockstepCoordinatorDetach(&coordinator, &c->driver);
	}
	GBASIOLockstepCoordinatorDeinit(&coordinator);
	consoles[0].asleep = consoles[1].asleep = 0;
	plugged = 0;
}

static int run(uint32_t frames) {
	uint32_t target[2];
	int i;
	for (i = 0; i < 2; ++i) {
		target[i] = consoles[i].core->frameCounter(consoles[i].core) + frames;
	}
	for (;;) {
		int pick = -1, spare = -1, done = 1;
		int32_t most = 0;
		for (i = 0; i < 2; ++i) {
			int32_t left = (int32_t) (target[i] - consoles[i].core->frameCounter(consoles[i].core));
			if (left > 0) {
				done = 0;
			}
			if (consoles[i].asleep) {
				continue;
			}
			spare = i;
			if (left > most) {
				most = left;
				pick = i;
			}
		}
		if (done) {
			return 1;
		}
		if (pick < 0) {
			pick = spare; /* the one ahead runs on, to wake the other */
		}
		if (pick < 0) {
			return 0; /* both asleep */
		}
		consoles[pick].core->runLoop(consoles[pick].core);
	}
}

static int load(struct Console* c, int id, const char* rom, const char* save) {
	struct VFile* vf;
	c->id = id;
	c->user.sleep = sleepConsole;
	c->user.wake = wakeConsole;
	c->user.requestedId = requestedId;
	c->core = mCoreFind(rom);
	if (!c->core || !c->core->init(c->core)) {
		return 0;
	}
	mCoreInitConfig(c->core, NULL);
	c->core->setVideoBuffer(c->core, c->video, GBA_VIDEO_HORIZONTAL_PIXELS);
	if (!mCoreLoadFile(c->core, rom)) {
		return 0;
	}
	vf = VFileOpen(save, O_CREAT | O_RDWR);
	if (!vf || !c->core->loadSave(c->core, vf)) {
		return 0;
	}
	c->core->reset(c->core);
	return 1;
}

static void shot(struct Console* c, const char* path) {
	FILE* f = fopen(path, "wb");
	int i;
	if (!f) {
		return;
	}
	fprintf(f, "P6\n%d %d\n255\n", GBA_VIDEO_HORIZONTAL_PIXELS, GBA_VIDEO_VERTICAL_PIXELS);
	for (i = 0; i < GBA_VIDEO_HORIZONTAL_PIXELS * GBA_VIDEO_VERTICAL_PIXELS; ++i) {
		uint32_t p = c->video[i]; /* 0x00BBGGRR */
		fputc(p & 0xFF, f);
		fputc((p >> 8) & 0xFF, f);
		fputc((p >> 16) & 0xFF, f);
	}
	fclose(f);
}

int main(int argc, char** argv) {
	static char line[20000];
	int i;
	if (argc != 5) {
		fprintf(stderr, "usage: linkemu ROM0 SAVE0 ROM1 SAVE1\n");
		return 2;
	}
	mLogSetDefaultLogger(&logger);
	for (i = 0; i < 2; ++i) {
		if (!load(&consoles[i], i, argv[1 + 2 * i], argv[2 + 2 * i])) {
			fprintf(stderr, "linkemu: could not load console %d\n", i);
			return 1;
		}
	}
	plug();
	while (fgets(line, sizeof(line), stdin)) {
		unsigned p = 0, a = 0, n = 0, k;
		int pos = 0;
		char path[1024];
		if (sscanf(line, "run %u", &n) == 1) {
			puts(run(n) ? "ok" : "deadlock");
		} else if (sscanf(line, "keys %u %u", &p, &n) == 2) {
			consoles[p & 1].core->setKeys(consoles[p & 1].core, n);
			puts("ok");
		} else if (sscanf(line, "read %u %u %u", &p, &a, &n) == 3) {
			struct mCore* core = consoles[p & 1].core;
			for (k = 0; k < n; ++k) {
				printf("%02x", (unsigned) core->busRead8(core, a + k) & 0xFF);
			}
			putchar('\n');
		} else if (sscanf(line, "write %u %u %n", &p, &a, &pos) == 2) {
			struct mCore* core = consoles[p & 1].core;
			char* hex = line + pos;
			unsigned byte;
			for (k = 0; sscanf(hex + 2 * k, "%2x", &byte) == 1; ++k) {
				core->busWrite8(core, a + k, byte);
			}
			puts("ok");
		} else if (sscanf(line, "shot %u %1023s", &p, path) == 2) {
			shot(&consoles[p & 1], path);
			puts("ok");
		} else if (!strncmp(line, "unplug", 6)) {
			unplug();
			puts("ok");
		} else if (!strncmp(line, "plug", 4)) {
			plug();
			puts("ok");
		} else if (sscanf(line, "reset %u", &p) == 1) {
			consoles[p & 1].core->reset(consoles[p & 1].core);
			puts("ok");
		} else if (!strncmp(line, "quit", 4)) {
			break;
		} else {
			puts("unknown command");
		}
		fflush(stdout);
	}
	unplug();
	return 0;
}
