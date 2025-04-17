#ifndef MYTERM_H
#define MYTERM_H

#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define MIN_SCREEN_ROWS 25
#define MIN_SCREEN_COLS 100
#define EDITABLE_CELL 0
#define IN_OUT_COUNT 7
#define COMMAND_CELL CounterForComand

enum colors
{
  BLACK = 0,
  RED = 1,
  GREEN = 2,
  YELLOW = 3,
  BLUE = 4,
  MAGENTA = 5,
  CYAN = 6,
  WHITE = 7,
  DEFAULT = 9
};

// Функции библиотеки myTerm
int mt_clrscr (void);
int mt_gotoXY (int x, int y);
int mt_getscreensize (int *rows, int *cols);
int mt_setfgcolor (enum colors color);
int mt_setbgcolor (enum colors color);
int mt_setdefaultcolor (void);
int mt_setcursorvisible (int value);
int mt_delline (void);

#endif