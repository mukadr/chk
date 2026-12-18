/* expect: #error VERSION is too old */
/* the tokens are not macro-expanded */
#define VERSION 1
#error VERSION is too old
