#include "include.h"

void
printBigNumbers (char filename[50], int x, int y)
{

    int bigchars[2] = { 0 };
    int count;

    int fd = open (filename, O_RDONLY);
    if (fd < 0)
    {
        return;
    }

    bc_bigcharread (fd, bigchars, 1, &count);

    close (fd);

    attron (COLOR_PAIR (1));
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            int value;
            bc_getbigcharpos2 (bigchars, i, j, &value);
            if (value)
            {
                mvprintw (5 + i + y, 10 + j + x, "#");
            }
            else
            {
                mvprintw (5 + i + y, 10 + j + x, " ");
            }
        }
    }
    attroff (COLOR_PAIR (1));

    refresh ();
}

void
Ramka (int NumberItem)
{
    char NumberItemChar[12];
    sprintf (NumberItemChar, "%d", NumberItem);

    attron (COLOR_PAIR (1));
    mvaddch (6, 61, ACS_ULCORNER);   // ┌
    mvaddch (6, 110, ACS_URCORNER);  // ┐
    mvaddch (17, 61, ACS_LLCORNER);  // └
    mvaddch (17, 110, ACS_LRCORNER); // ┘
    for (int i = 62; i < 110; i++)
    {
        mvaddch (6, i, ACS_HLINE);  // ─
        mvaddch (17, i, ACS_HLINE); // ─
    }
    for (int i = 7; i < 17; i++)
    {
        mvaddch (i, 61, ACS_VLINE);  // │
        mvaddch (i, 110, ACS_VLINE); // │
    }
    attroff (COLOR_PAIR (1));

    attron (COLOR_PAIR (3));
    mvprintw (6, 71, "Redaktiryemaiya yacheyka(big)");
    attroff (COLOR_PAIR (3));

    attron (COLOR_PAIR (4));
    for (int i = 0; i < 10; i++)
    {
        mvprintw (16, 90 + i, "%c", ' ');
    }
    mvprintw (16, 62, "Nomer redaktiryemoi yacheyki:");
    mvprintw (16, 92, "%s", NumberItemChar);
    attroff (COLOR_PAIR (4));
}

void
BigNumbers (int NumberItem)
{
    Ramka (NumberItem);
    generete ();

    char filename[50];
    int start_x = 52;
    int start_y = 3;

    for (int i = 0; i < 5; i++)
    {
        char symbol = masHEX[NumberItem][i];
        switch (symbol)
        {
        case '0': strcpy (filename, "myBigChars/bin/0.dat"); break;
        case '1': strcpy (filename, "myBigChars/bin/1.dat"); break;
        case '2': strcpy (filename, "myBigChars/bin/2.dat"); break;
        case '3': strcpy (filename, "myBigChars/bin/3.dat"); break;
        case '4': strcpy (filename, "myBigChars/bin/4.dat"); break;
        case '5': strcpy (filename, "myBigChars/bin/5.dat"); break;
        case '6': strcpy (filename, "myBigChars/bin/6.dat"); break;
        case '7': strcpy (filename, "myBigChars/bin/7.dat"); break;
        case '8': strcpy (filename, "myBigChars/bin/8.dat"); break;
        case '9': strcpy (filename, "myBigChars/bin/9.dat"); break;
        case 'A': strcpy (filename, "myBigChars/bin/10.dat"); break;
        case 'B': strcpy (filename, "myBigChars/bin/11.dat"); break;
        case 'C': strcpy (filename, "myBigChars/bin/12.dat"); break;
        case 'D': strcpy (filename, "myBigChars/bin/13.dat"); break;
        case 'E': strcpy (filename, "myBigChars/bin/14.dat"); break;
        case 'F': strcpy (filename, "myBigChars/bin/15.dat"); break;
        case '+': strcpy (filename, "myBigChars/bin/16.dat"); break;
        case '-': strcpy (filename, "myBigChars/bin/17.dat"); break;
        }
        printBigNumbers (filename, start_x, start_y);
        start_x = start_x + 10;
    }
}