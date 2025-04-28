#include "include.h"

int
comp (const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

void
generateItem (int mas[], int k)
{
    for (int i = 0; i < k; i++)
    {
        mas[i] = (rand () % N);
    }
    qsort (mas, k, sizeof (mas[0]), comp);
}

void
RamkaIN_OUT (int shift_x)
{
    attron (COLOR_PAIR (1));
    mvaddch (18, 0 + shift_x, ACS_ULCORNER);  // ┌
    mvaddch (18, 10 + shift_x, ACS_URCORNER); // ┐
    mvaddch (26, 0 + shift_x, ACS_LLCORNER);  // └
    mvaddch (26, 10 + shift_x, ACS_LRCORNER); // ┘

    for (int i = 1; i < 10; i++)
    {
        mvaddch (18, i + shift_x, ACS_HLINE); // ─
        mvaddch (26, i + shift_x, ACS_HLINE); // ─
    }

    for (int i = 19; i < 26; i++)
    {
        mvaddch (i, 0 + shift_x, ACS_VLINE);  // │
        mvaddch (i, 10 + shift_x, ACS_VLINE); // │
    }

    attroff (COLOR_PAIR (1));

    attron (COLOR_PAIR (6));
    mvprintw (18, 2 + shift_x, "IN--OUT");
    attroff (COLOR_PAIR (6));
}

void
In_Out (int k, int indexSymbol[])
{
    int shift_x = 65;

    for (int i = 0; i < k; i++)
    {
        char *indexSymbolChar = intToString (indexSymbol[i]);
        int length = strlen (indexSymbolChar);
        mvprintw (19 + i, 0 + shift_x, "%s", indexSymbolChar);
        mvprintw (19 + i, length + shift_x, ">");
        mvprintw (19 + i, 5 + shift_x, "%s", masHEX[indexSymbol[i]]);
    }
    RamkaIN_OUT (shift_x);

    keyboard (shift_x);
}

void
PicturePole (void)
{
    attron (COLOR_PAIR (1));
    mvprintw (27, 0, "Поле ввода:");
    attroff (COLOR_PAIR (1));
}

void
PictureSaveANDLoad (void)
{
    attron (COLOR_PAIR (7));
    mvprintw (27, 11,
              "                                                               "
              "                                     ");
    attroff (COLOR_PAIR (7));
}

void
PictureSaveANDLoadReturn (void)
{
    attron (COLOR_PAIR (1));
    mvprintw (27, 11,
              "                                                               "
              "                                     ");
    attroff (COLOR_PAIR (1));
}
