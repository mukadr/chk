#ifndef ALLOC_H
#define ALLOC_H

#include <stddef.h>

void *alloc(size_t size);
void *grow(void *p, size_t size);
int may_be_full(size_t n);

#endif
