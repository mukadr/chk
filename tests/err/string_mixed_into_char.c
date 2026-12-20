/* expect: the initialization of 'c' gives an array of 'char' a string of 'int' */
char c[4] = "ab" L"c";                  /* one wide piece makes the whole string wide */
