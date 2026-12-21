/* Every declaration of a function's name at file scope decides what inline means for it, wherever it is: here each name is declared several times, with other names between, and the one that decides comes last. */
static int counter;

inline int external(void);
int unrelated(void);
inline int external(void) { return counter; }   /* not an inline definition: the last declaration isn't inline, so it may refer to counter */
int another;
inline int external(void);
int external(void);

inline int later(void);
int unrelated(void);
inline int later(void);
int yet_another;
inline int later(void) { return 0; }    /* declared inline three times, defined after all of them */

int main(void)
{
    return external() + later();
}
