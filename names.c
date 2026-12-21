#include <stdlib.h>
#include <string.h>
#include "alloc.h"
#include "names.h"

/*
 * The distinct names read so far, each with a number: 1 for the first, 2 for
 * the next. The scanner looks a name up once, when it reads it, and the token
 * carries the number from there: two names are the same if their numbers are,
 * and a table about names can be an array the number indexes, with no text to
 * hash or compare again.
 *
 * slots is a hash table of the numbers, with 0 for an empty slot. A name goes
 * in the first empty slot from the one its hash picks. The table is at most
 * half full, so a search soon ends.
 */

struct name {
    const char *text;       /* not '\0'-terminated; it must last until chk exits, as a file's text does */
    int len;
    unsigned hash;          /* kept so that most other names are told apart without their text */
};

#define FIRST_SLOTS 4096    /* a power of two, so a hash picks a slot with a mask */

static struct name *names;  /* names[i] is the name numbered i; names[0] is not used */
static int nnames;          /* the last number given */
static int *slots;
static int nslots;

/* The slot of the name text, or the empty one where it belongs. */
static int find_slot(const char *text, int len, unsigned hash)
{
    const struct name *n;
    int i;

    for (i = (int)(hash & (unsigned)(nslots - 1)); slots[i] != 0; i = (i + 1) & (nslots - 1)) {
        n = &names[slots[i]];
        if (n->hash == hash && n->len == len && memcmp(n->text, text, len) == 0)
            break;
    }
    return i;
}

/* Make the table twice as big, or make it if there is none yet, and put every name in again. */
static void grow_table(void)
{
    int i, slot;

    nslots = nslots > 0 ? 2 * nslots : FIRST_SLOTS;
    slots = grow(slots, nslots * sizeof(*slots));
    memset(slots, 0, nslots * sizeof(*slots));
    names = grow(names, (nslots / 2 + 1) * sizeof(*names));
    /* These names are distinct already. Only look for an empty slot, even if two hashes match. */
    for (i = 1; i <= nnames; i++) {
        slot = (int)(names[i].hash & (unsigned)(nslots - 1));
        while (slots[slot] != 0)
            slot = (slot + 1) & (nslots - 1);
        slots[slot] = i;
    }
}

/* The number of the name text: a new one if it has not been read before. The hash is FNV-1a. */
int name_number(const char *text, int len)
{
    unsigned hash = NAME_HASH_START;
    int i;

    for (i = 0; i < len; i++)
        hash = NAME_HASH_STEP(hash, text[i]);
    return hashed_name_number(text, len, hash);
}

int hashed_name_number(const char *text, int len, unsigned hash)
{
    int i;

    if (nnames == nslots / 2)
        grow_table();
    i = find_slot(text, len, hash);
    if (slots[i] == 0) {
        slots[i] = ++nnames;
        names[nnames].text = text;
        names[nnames].len = len;
        names[nnames].hash = hash;
    }
    return slots[i];
}
