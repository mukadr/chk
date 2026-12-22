/* expect: '#if' without '#endif' */
/* expect: '#endif' without '#if' */
/* an if-section must end in the file it starts in: this #endif isn't the header's */
#include "include/open_if.h"
#endif
