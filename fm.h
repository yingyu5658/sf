#ifndef SF_FM_H
#define SF_FM_H

#include <ncurses.h>

#include "wm.h"

typedef struct {
    window *fm_l, *fm_r;
    char** cur_contents;
    char** next_dir_contents;
    int content_idx;
} fm_info;

static fm_info* fm_w_init(terminal* t);
void fm_getdir(fm_info* f);
fm_info* fm_init(terminal* t);

#endif /* SF_FM_H */
