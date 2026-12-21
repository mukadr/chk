/*
 * A path an #include finds no file at isn't tried again. A header only in
 * the second -I directory misses in the first one each time, then is found:
 * the miss is remembered, never the header. None is guarded, so each is read
 * each time.
 */
#include <known_only_next.h>
#include <known_only_next.h>
#include "known_only_next.h"            /* misses next to this file too */
#include "include/known_beside.h"
#include "include/known_beside.h"
