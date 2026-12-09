/* expect: macro_error_position.c:4:9: error: expected ';', found '2' */
/* an error inside an expansion is reported where the macro was used */
#define TWO_NUMBERS 1 2
int x = TWO_NUMBERS;
