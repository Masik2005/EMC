#include "../include/myTerm.h"

int
mt_clrscr ()
{
  printf ("\033[H\033[2J");
  return 0;
}

int
mt_gotoXY (int row, int col)
{
  int rows, cols;
  if (mt_getscreensize (&rows, &cols) == -1)
    return -1;
  if (row > rows || row <= 0 || col > cols || col <= 0)
    return -1;
  printf ("\033[%d;%dH", row, col);
  return 0;
}

int
mt_getscreensize (int *rows, int *cols)
{
  struct winsize ws;
  if (ioctl (1, TIOCGWINSZ, &ws))
    return -1;
  *rows = ws.ws_row;
  *cols = ws.ws_col;
  return 0;
}

int
mt_setfgcolor (enum colors color)
{
  printf ("\033[38;5;%dm", color);
  return 0;
}

int
mt_setbgcolor (enum colors color)
{
  printf ("\033[48;5;%dm", color);
  return 0;
}

int
mt_setdefaultcolor ()
{
  printf ("\033[0m");
  return 0;
}

int
mt_setcursorvisible (int value)
{
  const char *cmd = value ? "\033[?25h" : "\033[?25l";
  if (write (STDOUT_FILENO, cmd, 6) != 6)
    return -1;
  return 0;
}

int
mt_delline ()
{
  if (write (STDOUT_FILENO, "\033[2K", 4) != 4)
    return -1;
  return 0;
}