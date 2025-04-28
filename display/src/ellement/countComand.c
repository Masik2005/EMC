#include "include.h"

void
ContCommand (int CountCommand, int NumberItem)
{

    char *tempString = intToString (CountCommand);
    int len = strlen (tempString);
    char CountCommandChar[len - 1];
    char CountCommandCharHEX[6];
    for (int i = 0; i < len - 1; i++)
    {
        CountCommandChar[i] = tempString[i + 1];
    }
    decimalToHexWindow (NumberItem, CountCommandCharHEX);

    attron (COLOR_PAIR (1));
    mvaddch (3, 61, ACS_ULCORNER); // ┌
    mvaddch (3, 86, ACS_URCORNER); // ┐
    mvaddch (4, 61, ACS_VLINE);    // │
    mvaddch (4, 86, ACS_VLINE);    // │
    mvaddch (5, 61, ACS_LLCORNER); // └
    mvaddch (5, 86, ACS_LRCORNER); // ┘
    for (int i = 0; i < 24; i++)
    {
        mvaddch (3, i + 62, ACS_HLINE); // ─
        mvaddch (5, i + 62, ACS_HLINE); // ─
    }

    mvprintw (4, 65, "T: 00");
    mvprintw (4, 68, "%s", CountCommandChar);
    mvprintw (4, 73, "IC: +000E");
    mvprintw (4, 77, "%s", CountCommandCharHEX);

    attron (COLOR_PAIR (2));
    mvprintw (3, 67, "Count command");
    attroff (COLOR_PAIR (2));
}

void
Command ()
{
    attron (COLOR_PAIR (1));
    mvaddch (3, 87, ACS_ULCORNER);  // ┌
    mvaddch (3, 110, ACS_URCORNER); // ┐
    mvaddch (4, 87, ACS_VLINE);     // │
    mvaddch (4, 110, ACS_VLINE);    // │
    mvaddch (5, 87, ACS_LLCORNER);  // └
    mvaddch (5, 110, ACS_LRCORNER); // ┘
    for (int i = 3; i < 25; i++)
    {
        mvaddch (3, i + 85, ACS_HLINE); // ─
        mvaddch (5, i + 85, ACS_HLINE); // ─
    }

    for (int i = 0; i < 15; i++)
    {
        mvprintw (4, 94 + i, "%c", ' ');
    }


    mvprintw (4, 94, "+ %s : %s", "00", "01");

    attroff (COLOR_PAIR (1));

    attron (COLOR_PAIR (2));
    mvprintw (3, 95, "Command");
    attroff (COLOR_PAIR (2));
}