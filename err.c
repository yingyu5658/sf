#include "err.h"

#include <curses.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "log.h"

void die(const char *err, ...)
{
	va_list p;
	va_start(p, err);
	log_write(LOG_ERR, err, p);
	va_end(p);
	endwin();
	exit(128);
}
