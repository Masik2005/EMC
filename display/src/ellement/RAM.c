#include "include.h"

void
decimalToHex (int num, char *result)
{
    if (num < 0)
    {
        result[0] = '-';
        num = -num;
    }
    else
    {
        result[0] = '+';
    }
    snprintf (result + 1, 5, "%04X", num);
}

void
OperativaZnac ()
{
    srand (time (NULL));
    sc_memoryInit ();

    int value = (rand () % 32768) - 16384;
    sc_memorySet (0, value);
    int iterator = rand () % N;
    for (int i = 1; i < iterator; i++)
    {
        int address = rand () % N;
        value = (rand () % 32768) - 16384;
        sc_memorySet (address, value);
    }

    for (int i = 0; i < N; i++)
    {
        char *bin = decimalToBinary (RAM[i]);

        masHEX[i][0] = (RAM[i] < 0) ? '-' : '+';

        char a[7], b[7];
        for (int j = 0; j < 7; j++)
        {
            a[j] = bin[j + 1];
            b[j] = bin[j + 8];
        }

        char hex1[3], hex2[3];
        bin_to_hex (a, hex1);
        bin_to_hex (b, hex2);

        masHEX[i][1] = hex1[0];
        masHEX[i][2] = hex1[1];
        masHEX[i][3] = hex2[0];
        masHEX[i][4] = hex2[1];
    }

    sc_memorySave ("mySimpleComputer/bin/DataBase.dat");
}

void
Opetariva (int numberItem)
{
    start_color ();

    attron (COLOR_PAIR (2));
    mvprintw (0, 21, "Operativnaya pamat"); // 0 - строка, с 20 символа
    attroff (COLOR_PAIR (2));

    attron (COLOR_PAIR (1));
    mvaddch (0, 0, ACS_ULCORNER); // ┌
    for (int i = 1; i < 20; i++)
    {
        mvaddch (0, i, ACS_HLINE); // ─
    }
    for (int i = 40; i < 60; i++)
    {
        mvaddch (0, i, ACS_HLINE); // ─
    }
    for (int i = 0; i < 60; i++)
    {
        mvaddch (14, i, ACS_HLINE); // ─
    }
    mvaddch (0, 60, ACS_URCORNER); // ┐

    for (int i = 1; i < 14; i++)
    {
        mvaddch (i, 0, ACS_VLINE);  // │
        mvaddch (i, 60, ACS_VLINE); // │
    }

    mvaddch (14, 0, ACS_LLCORNER);  // └
    mvaddch (14, 60, ACS_LRCORNER); // ┘

    int j = 0, h = 1;
    for (int i = 0; i < N; i++, j++)
    {
        if (j == 10)
        {
            j = 0;
            h++;
        }
        if (i == numberItem)
        {
            attron (COLOR_PAIR (5));
            mvprintw (h, 6 * j + 1, "%s", masHEX[i]);
            attroff (COLOR_PAIR (5));
        }
        else
        {
            mvprintw (h, 6 * j + 1, "%s", masHEX[i]);
        }
    }

    attroff (COLOR_PAIR (1));
}