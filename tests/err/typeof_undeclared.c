/* options: -std=gnu11 */
/* expect: 'u' undeclared */
/* typeof's expression is checked as any other, though not evaluated. */
typeof(u + 1) x;
