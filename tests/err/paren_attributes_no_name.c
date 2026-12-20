/* options: -std=gnu11 */
/* expect: expected identifier, found ')' */
/* A declarator after the attributes needs its name. */
int (__attribute__((unused)))x;
