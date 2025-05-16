#include "include.h"

void
RegisterFlag (int numberItem, int error, int T)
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

    printFlagsDisplay (numberItem, error, T);

    attroff (COLOR_PAIR (1));
    attron (COLOR_PAIR (2));
    mvprintw (0, 92, "Register flagov");
    attroff (COLOR_PAIR (2));
}

void
printFlagsDisplay (int numberItem, int error, int T)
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

    if (T == 0)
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
    const char masERROR[16][3]
        = { "00", "01", "0A", "0B", "14", "15", "1E", "1F",
            "20", "21", "28", "29", "2A", "2B", "3E", "3F" };

    for (int j = 0; j < N; j++)
    {
        char mas[3];
        mas[0] = masHEX[j][1];
        mas[1] = masHEX[j][2];
        mas[2] = '\0';

        int found = 0;
        for (int i = 0; i < 16; i++)
        {
            if (strcmp (mas, masERROR[i]) == 0)
            {
                found = 1;
                break;
            }
        }

        if (!found)
        {
            return 1; // хотя бы одно не совпадает
        }
    }

    return 0; // все совпали
}

int
CheckErrorCommand (int n)
{
    char masERROR[16][3]
        = { "00\0", "01\0", "0A\0", "0B\0", "14\0", "15\0", "1E\0", "1F\0",
            "20\0", "21\0", "28\0", "29\0", "2A\0", "2B\0", "3E\0", "3F\0" };
    char mas[3];
    mas[0] = masHEX[n][1];
    mas[1] = masHEX[n][2];
    mas[2] = '\0';
    int check = 0;

    for (int i = 0; i < 14; i++)
    {
        if (strcmp (mas, masERROR[i]) == 0)
        {
            check++;
        }
    }

    if (check > 0)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}
