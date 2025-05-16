#include "../include/myTerm.h"
#include "../myTerm/src/variable.h"
#include <stdio.h>

int
main ()
{
#ifdef CLRSCR
    mt_clrscr ();
#endif

#ifdef GOTOXY
    mt_gotoXY (10, 10);
#endif

#ifdef GETSCREENSIZE
    int x = 0, y = 0;
    mt_getscreensize (&y, &x);
    printf ("Размер экрана: x = %d, y = %d", x, y);
#endif

#ifdef SETFGCOLOR
    mt_setfgcolor (RED);
    printf ("Красный цвет");
    getchar ();
    mt_setfgcolor (GREEN);
    printf ("Зелёный цвет");
    getchar ();
    mt_setfgcolor (YELLOW);
    printf ("Жёлтый цвет");
    getchar ();
    mt_setfgcolor (BLUE);
    printf ("Синий цвет");
    getchar ();
    mt_setfgcolor (MAGENTA);
    printf ("Пурпурный цвет");
    getchar ();
    mt_setfgcolor (CYAN);
    printf ("Голубой цвет");
    getchar ();
    mt_setfgcolor (WHITE);
    printf ("Белый цвет");
    getchar ();
    mt_setfgcolor (DEFAULT);
    printf ("Обычный цвет\n");
#endif

#ifdef SETBGCOLOR
    mt_setbgcolor (RED);
    printf ("Красный цвет");
    getchar ();
    mt_setbgcolor (GREEN);
    printf ("Зелёный цвет");
    getchar ();
    mt_setbgcolor (YELLOW);
    printf ("Жёлтый цвет");
    getchar ();
    mt_setbgcolor (BLUE);
    printf ("Синий цвет");
    getchar ();
    mt_setbgcolor (MAGENTA);
    printf ("Пурпурный цвет");
    getchar ();
    mt_setbgcolor (CYAN);
    printf ("Голубой цвет");
    getchar ();
    mt_setbgcolor (WHITE);
    printf ("Белый цвет");
    getchar ();
    mt_setbgcolor (DEFAULT);
    printf ("Обычный цвет\n");
#endif

#ifdef SETDEFAULTCOLOR
    mt_setdefaultcolor ();
#endif

#ifdef SETCURSORVISIBLE
    int i = 0;
    while (i < 2000000)
    {
        mt_setcursorvisible (0);
        i++;
    }
#endif

#ifdef DELLINE
    printf ("Эта строка будет очищена");
    fflush (stdout);
    getchar ();
    mt_delline ();
    printf ("Другая строка на месте прошлой\n\n");
    fflush (stdout);
#endif

    // блок 2

#ifdef PRINTCELL
    int address;
    address = 5;
    RAM[address] = 0b10010010;
    printCellMyTerm (address, GREEN, RED);
#endif

#ifdef PRINTFLAGS
    flagsMyTerm = FLAG_ZERO | FLAG_OVERFLOW;
    printFlagsMyTerm (); // Проверяем вывод, флаги должны быть выведены как
                         // ZO__
    flagsMyTerm = 0;
#endif

#ifdef PRINTDECODEDCOMMAND
    int value = 10;
    printDecodedCommandMyTerm (value);
#endif

#ifdef PRINTACCUMULATOR
    AccumulatorMyTerm = 42;
    printAccumulatorMyTerm ();
#endif

#ifdef PRINTCOUNTERS
    CounterForComandMyTerm = 7;
    printCountersMyTerm ();
#endif

#ifdef PRINTTERM
    int address2 = 10;
    RAM[address2] = 255;
    printf ("Testing printTerm (input mode):\n");
    printTerm (address2, 1); // Ожидается вывод: Address: 10 >
    printf ("Testing printTerm (output mode):\n");
    printTerm (address2, 0); // Ожидается вывод: Address: 10 Value: 255
#endif

#ifdef PRINTCOMMAND
    CounterForComandMyTerm = 1;
    RAM[CounterForComandMyTerm] = 42;
    printCommand (); // Ожидается вывод: Command: 42 (Hex: 2A)
#endif
}