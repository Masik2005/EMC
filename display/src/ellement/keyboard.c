#include "include.h"

void
keyboard (int shift_x)
{
    attron (COLOR_PAIR (1));
    for (int i = 0; i < 34; i++)
    {
        mvaddch (18, i + 11 + shift_x, ACS_HLINE); // ─
        mvaddch (26, i + 11 + shift_x, ACS_HLINE); // ─
    }
    for (int i = 18; i < 26; i++)
    {
        mvaddch (i, 11 + shift_x, ACS_VLINE); // │
        mvaddch (i, 45 + shift_x, ACS_VLINE); // │
    }
    mvaddch (18, 11 + shift_x, ACS_ULCORNER); // ┌
    mvaddch (18, 45 + shift_x, ACS_URCORNER); // ┐
    mvaddch (26, 11 + shift_x, ACS_LLCORNER); // └
    mvaddch (26, 45 + shift_x, ACS_LRCORNER); // ┘

    int r = 4;
    mvprintw (20, 12 + shift_x + r, "l - load");
    mvprintw (20, 25 + shift_x + r, "s - save");
    mvprintw (21, 12 + shift_x + r, "i - reset");
    mvprintw (21, 25 + shift_x + r, "r - run");
    mvprintw (22, 12 + shift_x + r, "ESC - exit");
    mvprintw (23, 12 + shift_x + r, "F5 - accumulator");
    mvprintw (24, 12 + shift_x + r, "F6 - instruction counter");

    attroff (COLOR_PAIR (1));

    attron (COLOR_PAIR (6));
    mvprintw (18, 25 + shift_x, "KLAVISHI");
    attroff (COLOR_PAIR (6));
}