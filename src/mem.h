#ifndef SS_MEM_H
#define SS_MEM_H

#include <stddef.h>

void *xmalloc(size_t size);
void *xrealloc(void *p, size_t size);
void free_pointer_array(void **array, size_t len);

#endif /* SS_MEM_H */
