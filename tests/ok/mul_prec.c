int main(void)
{
    return 1 + 2 * 3;
}

int f(void) { return 2 * 3 + 4; }

int g(void) { return 10 / 2 % 3 - 1 * 7; }

/* a slash not followed by a star is division, not a comment */
int h(void) { return 8/2 + 8 / /* comment */ 2; }
