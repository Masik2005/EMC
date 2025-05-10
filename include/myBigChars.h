#ifndef MY_BIG_CHARS_H
#define MY_BIG_CHARS_H

#include "myTerm.h"
#include <fcntl.h>
#include <stdlib.h>

#define BLOCK_CHAR "\u2588"

int bc_strlen (const char *str);
int bc_printA (const char *str);
int bc_box (int x1, int y1, int x2, int y2, enum colors box_fg,
            enum colors box_bg, const char *header, enum colors header_fg,
            enum colors header_bg);
int bc_setbigcharpos (int *big, int x, int y, int value);
int bc_getbigcharpos (int *big, int x, int y, int *value);
int bc_printbigchar (int big[2], int x, int y, enum colors fg, enum colors bg);
int bc_bigcharwrite (int fd, int *big, int count);
int bc_bigcharread (int fd, int *big, int need_count, int *count);

#endif
