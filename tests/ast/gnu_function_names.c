/* options: -std=gnu11 */
/* GNU C declares __FUNCTION__ and __PRETTY_FUNCTION__ in every function body, as __func__ is, which in C they are the same as: the kernel's WARN messages name the function so. */
int puts(const char *);
void warn(void)
{
    puts(__PRETTY_FUNCTION__);
    puts(__FUNCTION__);
    puts(__func__);
}
