#include "keys.h"

#include "display.h"
#include "err.h"
#include "fm.h"
#include "log.h"
#include "mem.h"
#include "utils.h"
#include "wm.h"
#include <errno.h>
#include <linux/limits.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool keymap = false;

void
handling_keys(int ch, fm_info *i)
{
	log_write(LOG_INFO, "ch = %d", ch);
	/* Control(C) or Alt(M) */
	if (ch < 32) {
		switch (ch) {
		case 14: /* C-n, scroll down in Emacs*/
			fm_entries_scroll(i, 1);
			break;
		case 16: /* C-p scroll up in Emacs */
			fm_entries_scroll(i, -1);
			break;
			/* Page down */
		case 4:	 /* C-d, for Vi users' habit */
		case 22: /* C-v, for Emacs users' habit*/
			fm_entries_scroll(i, i->windows[PANE_LEFT]->height / 2);
			break;
			/* Page up */
		case 21: /* C-u */
		case 27: /* M-v */
			fm_entries_scroll(i,
					  -(i->windows[PANE_LEFT]->height / 2));
			break;
		}

		return;
	}

	switch (ch) {
#ifdef KEY_RESIZE
	case KEY_RESIZE:
		handle_resize();
		/* TODO: redraw ui */
		break;
#endif
	/* Quit */
	case 'q':
		endwin();
		exit(0);
	/* Down */
	case 'j':
		fm_entries_scroll(i, 1);
		break;
	case 'k':
		fm_entries_scroll(i, -1);
		break;
	case 'h':
		fm_cd_up(i);
		break;
	case 'l':
		fm_cd_down(i);
		break;
	case 'o':
	case '\n':
	case '\r':
	case KEY_ENTER:
		log_write(LOG_INFO, "Open file");
		if (!(i->cur->items[i->cursor].is_dir)) {
			char filepath[PATH_MAX];
			size_t len =
			    snprintf(filepath, PATH_MAX, "%s/%s", i->cwd,
				     i->cur->items[i->cursor].name);
			if (len >= PATH_MAX) {
				die("snprintf failed");
			}

			char *argv[] = {enveditor, filepath, NULL};
			open_with_editor(argv);
		} else {
			fm_cd_down(i);
		}
		break;
	case '+':
		new_dir(i);
		break;
	case 'R':
	case 'r': {
		fm_rename(i);
		break;
	}
	case 'd': {
		char path[PATH_MAX] = {0};
		size_t len = snprintf(path, sizeof(path), "%s/%s", i->cwd,
				      i->cur->items[i->cursor].name);

		if (len >= PATH_MAX) {
			die("Itmes length error");
		}

		if (fm_rm(path) == 0) {
			need_redraw = true;
			fm_getdir(i->cur, i->cwd);
		} else {
			log_write(LOG_ERR, "%s", strerror(errno));
		}

		break;
	}

	default:
		return;
	}

	need_redraw = true;
}
