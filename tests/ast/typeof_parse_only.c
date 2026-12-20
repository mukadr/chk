/* options: -std=gnu11 --parse-only */
/* Without the semantic phase, typeof of an expression stays as written: only that phase knows its type. */
int i;
typeof(i + 1) a;
const __typeof__(*&i) *b;
__typeof_unqual__(i) c[2];
