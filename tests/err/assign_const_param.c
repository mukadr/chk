/* expect: '+=' can't change a const object */
void g(const int n) { n += 1; }
