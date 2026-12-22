#ifndef GUARD_CONSTANTS_DITTO_LINK_H
#define GUARD_CONSTANTS_DITTO_LINK_H

// Project Ditto's identity on the link cable (src/link.c).
// Two games link only if the magic, this version and the build's data
// fingerprint (tools/ditto/link_fingerprint.py) are all the same.
//
// The fingerprint changes by itself when the battle engine or the Pokemon,
// move and item data change. Raise DITTO_LINK_VERSION by hand for a change
// that matters to a link but lives in a file the fingerprint does not read.
#define DITTO_LINK_VERSION      2
#define DITTO_LINK_MAGIC        0x54544944 // "DITT"

// Set in the link type this game sends, so an original game reads it as
// "a different selection" and backs out cleanly.
#define DITTO_LINKTYPE_TAG      0xD1770000

#endif // GUARD_CONSTANTS_DITTO_LINK_H
