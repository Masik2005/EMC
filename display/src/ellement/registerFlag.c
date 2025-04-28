#include "include.h"

void
RegisterFlag (int numberItem, int error)
{
    attron (COLOR_PAIR (1));
    mvaddch (0, 87, ACS_ULCORNER);  // ┌
    mvaddch (0, 110, ACS_URCORNER); // ┐
    mvaddch (1, 87, ACS_VLINE);     // │
    mvaddch (1, 110, ACS_VLINE);    // │
    mvaddch (2, 87, ACS_LLCORNER);  // └
    mvaddch (2, 110, ACS_LRCORNER); // ┘
    for (int i = 3; i < 25; i++)
    {
        mvaddch (0, i + 85, ACS_HLINE); // ─
        mvaddch (2, i + 85, ACS_HLINE); // ─
    }

    printFlagsDisplay (numberItem, error);

    attroff (COLOR_PAIR (1));
    attron (COLOR_PAIR (2));
    mvprintw (0, 92, "Register flag");
    attroff (COLOR_PAIR (2));
}

void
printFlagsDisplay (int numberItem, int error)
{
    int count = RAM[numberItem];

    if (count < -16384 || count > 16383)
    {
        mvprintw (1, 93, "P"); // переполнение
    }
    else
    {
        mvprintw (1, 93, "_");
    }

    if (0)
    {
        mvprintw (1, 96, "0"); // ошибка деления на ноль
    }
    else
    {
        mvprintw (1, 96, "_");
    }

    if (0)
    {
        mvprintw (1, 99, "M"); // выход за границы памяти
    }
    else
    {
        mvprintw (1, 99, "_");
    }

    if (1)
    {
        mvprintw (1, 102, "T"); // игнорирование тактовых импульсов
    }
    else
    {
        mvprintw (1, 102, "_");
    }

    if (error == 1)
    {
        mvprintw (1, 105, "E"); // получена неверная команда
    }
    else
    {
        mvprintw (1, 105, "_");
    }
}

int
CheckError ()
{
    for (int i = 0; i < N; i++)
    {
        if (masHEX[i][1] == '-')
        {
            return 1;
        }
    }
    return 0;
}