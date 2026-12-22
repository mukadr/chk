/* options: -fmax-errors=2 */
/* expect: #error one */
/* expect: #error two */
/* -fmax-errors says when to stop: there is no third */
#error one
#error two
#error three
