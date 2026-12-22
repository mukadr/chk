/* options: -I tests/pp/include */
/* A header with #pragma once is read once, though it has no #ifndef guard. */
#include "include/once.h"
#include "include/once.h"
/* the same file by other paths */
#include <once.h>
#include "include/../include/once.h"
/* the pragma may come late, and holds from there on: the header includes itself */
#include "include/once_late.h"
#include "include/once_late.h"
/* a pragma in a group that is left out does nothing */
#include "include/once_left_out.h"
#include "include/once_left_out.h"
/* two files with the same text are two files */
#include "include/once_same.h"
#include "include/deeper/once_same.h"
