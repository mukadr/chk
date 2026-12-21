/*
 * A header that is all one #ifndef section adds nothing once its macro is
 * defined, so chk doesn't read it again. Each header here is included twice,
 * and each but the first is no such header: it must be read both times.
 */
#include "include/guard_ok.h"
#include "include/guard_ok.h"
/* a token after the #endif */
#include "include/guard_after.h"
#include "include/guard_after.h"
/* a token before the #ifndef */
#include "include/guard_before.h"
#include "include/guard_before.h"
/* a directive before it: the #undef makes the section kept again */
#include "include/guard_undef_first.h"
#include "include/guard_undef_first.h"
/* an #else, or an #elif, at the #ifndef's own level */
#include "include/guard_else.h"
#include "include/guard_else.h"
#include "include/guard_elif.h"
#include "include/guard_elif.h"
/* a second section after the first */
#include "include/guard_two.h"
#include "include/guard_two.h"
/* a section whose macro the header never defines */
#include "include/guard_never.h"
#include "include/guard_never.h"
/* a guarded header whose macro is undefined in between */
#include "include/guard_later.h"
#undef GUARD_LATER_H
#include "include/guard_later.h"
/* an #ifdef section, kept while its macro is defined */
#define GUARD_IFDEF_ON
#include "include/guard_ifdef.h"
#include "include/guard_ifdef.h"
/* a header that includes a guarded one inside its own section, and has a token after it */
#include "include/guard_outer.h"
#include "include/guard_outer.h"
/* a directive after the #endif */
#include "include/guard_directive_after.h"
#undef DIRECTIVE_AFTER
#include "include/guard_directive_after.h"
DIRECTIVE_AFTER
/* a token, then an empty header, before the #ifndef: the empty header changes nothing about the one that includes it */
#include "include/guard_after_empty.h"
#include "include/guard_after_empty.h"
