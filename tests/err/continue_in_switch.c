/* expect: 'continue' outside a loop */
void f(int n)
{
    switch (n) {
    case 1:
        continue;       /* break may end a switch, but continue needs a loop */
    }
}
