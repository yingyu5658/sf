#include "mem.h"

#include <curses.h>
#include <stddef.h>
#include <stdlib.h>

#include "err.h"

void *xmalloc(size_t size) {
    void *rtn = malloc(size);
    if (!rtn) {
        endwin();
        die("Out of memory");
    }
    return rtn;
}
