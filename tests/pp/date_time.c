/* __DATE__ and __TIME__ are when chk runs: the runner fixes that with SOURCE_DATE_EPOCH. */
const char *date = __DATE__;    /* "Mmm dd yyyy", with a space for the first digit of a day under 10 */
const char *time = __TIME__;    /* "hh:mm:ss", with zeros */
#if defined __DATE__ && defined __TIME__
int both_defined;
#endif
