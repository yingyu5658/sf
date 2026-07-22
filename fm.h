#ifndef SF_FM_H
#define SF_FM_H

#include <ncurses.h>

#include "wm.h"

typedef struct {
	char name[256];
	int is_dir;
} file_item;

static fm_info* fm_w_init(terminal* t);
void fm_getdir(fm_info* f);
fm_info* fm_init(terminal* t);

#endif /* SF_FM_H */
