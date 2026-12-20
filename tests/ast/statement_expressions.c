/* options: -std=gnu11 */
/* GNU C's statement expression: its value is its last statement's, converted as a value is, if that is an expression statement; break in it is the loop's around it. */
#define max(a, b) ({ typeof(a) _a = (a); typeof(b) _b = (b); _a > _b ? _a : _b; })
int g(int x, long y)
{
    long m = max(x, y);
    const int c[2] = { 1, 2 };
    ({ x++; });
    while (x)
        ({ if (x > 9) break; x--; });
    x = ({ c; })[1] + (int) sizeof ({ x; });     /* followed by [], and as sizeof's operand */
    ++({ &x; })[0];                     /* as ++'s operand */
    x = ({ again: x; }) + ({ one: two: 1; });     /* a label on the last statement doesn't change its value */
    return ({ int t = x * 2; t + 1; }) + (int) m + *({ c; });
}
void h(void)
{
    ({ if (1) h(); });                  /* void: the last statement is no expression one */
}
