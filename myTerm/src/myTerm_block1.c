#include "../../include/myTerm.h"

int
mt_clrscr (void)
{
    return write (STDOUT_FILENO, "\033[2J\033[H", 7) == 7 ? 0 : -1;
}

int
mt_gotoXY (int x, int y)
{
    char buf[16];
    int len = snprintf (buf, sizeof (buf), "\033[%d;%dH", x, y);
    return write (STDOUT_FILENO, buf, len) == len ? 0 : -1;
}

int
mt_getscreensize (int *y, int *x)
{
    struct winsize ws;
    if (ioctl (STDOUT_FILENO, TIOCGWINSZ, &ws) == -1)
        return -1;
    *y = ws.ws_row;
    *x = ws.ws_col;
    return 0;
}

int
mt_setfgcolor (enum colors color)
{
    char buf[8];
    int len = snprintf (buf, sizeof (buf), "\033[%dm", color);
    return write (STDOUT_FILENO, buf, len) == len ? 0 : -1;
}

int
mt_setbgcolor (enum colors color)
{
    char buf[8];
    int len = snprintf (buf, sizeof (buf), "\033[%dm", color + 10);
    return write (STDOUT_FILENO, buf, len) == len ? 0 : -1;
}

int
mt_setdefaultcolor (void)
{
    return write (STDOUT_FILENO, "\033[0m", 4) == 4 ? 0 : -1;
}

int
mt_setcursorvisible (int value)
{
    return write (STDOUT_FILENO, value ? "\033[?25h" : "\033[?25l", 6) == 6
               ? 0
               : -1;
}

int
mt_delline (void)
{
    return write (STDOUT_FILENO, "\033[2K\r", 4) == 4 ? 0 : -1;
}
