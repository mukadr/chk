/* expect: invalid preprocessing directive '#bogus' */
/* expect: unexpected character '@' */
/* the errors come in order: the line after a directive is not read before the directive is carried out */
#bogus
@
