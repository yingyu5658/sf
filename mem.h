#ifndef SS_MEM_H
#define SS_MEM_H

#include <stddef.h>

void *xmalloc(size_t size);
void *xrealloc(void *p, size_t size);

#endif /* SS_MEM_H */
