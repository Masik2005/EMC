#include "include.h"

void
Batery (int num)
{
    attron (COLOR_PAIR (1));
    mvaddch (0, 61, ACS_ULCORNER); // ┌
    mvaddch (0, 86, ACS_URCORNER); // ┐
    mvaddch (1, 61, ACS_VLINE);    // │
    mvaddch (1, 86, ACS_VLINE);    // │
    mvaddch (2, 61, ACS_LLCORNER); // └
    mvaddch (2, 86, ACS_LRCORNER); // ┘
    for (int i = 0; i < 24; i++)
    {
        mvaddch (0, i + 62, ACS_HLINE); // ─
        mvaddch (2, i + 62, ACS_HLINE); // ─
        mvprintw (1, i + 62, "%c", ' ');
    }
    attron (COLOR_PAIR (2));
    mvprintw (0, 69, "Accumulator");
    attroff (COLOR_PAIR (2));

    attron (COLOR_PAIR (1));
    if (num == -99999)
    {
        mvprintw (1, 72, "ERROR");
        attroff (COLOR_PAIR (1));
        return;
    }
    else
    {
        mvprintw (1, 65, "sc:");
        mvprintw (1, 75, "hex:");
        char hex[6];
        decimalToHexWindow (binary_to_decimal (decimalToBinary (num)), hex);

        char *bin = decimalToBinary (num);
        char sc_rezult[6], a[7], b[7], hex1[3], hex2[3];
        sc_rezult[0] = (num < 0) ? '-' : '+';

        for (int j = 0; j < 7; j++)
        {
            a[j] = bin[j + 1];
            b[j] = bin[j + 8];
        }

        bin_to_hex (a, hex1);
        bin_to_hex (b, hex2);

        sc_rezult[1] = hex1[0];
        sc_rezult[2] = hex1[1];
        sc_rezult[3] = hex2[0];
        sc_rezult[4] = hex2[1];

        mvprintw (1, 69, "%s", sc_rezult);
        mvprintw (1, 80, "%s", hex);
        attroff (COLOR_PAIR (1));
    }
}