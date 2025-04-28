#include "ellement/include.h"
#include <ncurses.h>
#include <stdio.h>

void
clear_input_buffer ()
{
    while (getch () != ERR)
        ;
}

int error[] = {0, 1, 10, 11, 20,21,30,31, 32, 33, 40, 41, 42, 43, 51, 52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76};

void
Rendering (int NumberItem, int CountCommand, int Error, int indexSymbol[],
           int NumberAccumulator, int NumberСommandСounter)
{

    In_Out (7, indexSymbol);

    Opetariva (NumberItem);
    Format (NumberItem);
    RegisterFlag (NumberItem, Error);
    Batery (NumberAccumulator);
    ContCommand (CountCommand, NumberСommandСounter);
    Command ();
    BigNumbers (NumberItem);
}

int
main ()
{
    int NumberItem = 0;
    int CountCommand = 0;
    int Error = 0;

    int NumberAccumulator = -1, NumberСommandСounter = -2;

    // для поля in-out
    int indexSymbol[7];
    generateItem (indexSymbol, 7);

    setlocale (LC_ALL, "");
    initscr ();
    start_color ();
    noecho ();
    curs_set (0);

    init_pair (1, COLOR_WHITE, COLOR_BLACK);
    init_pair (2, COLOR_RED, COLOR_BLACK);
    init_pair (3, COLOR_RED, COLOR_WHITE);
    init_pair (4, COLOR_BLUE, COLOR_BLACK);
    init_pair (5, COLOR_BLACK, COLOR_WHITE);
    init_pair (6, COLOR_GREEN, COLOR_WHITE);
    init_pair (7, COLOR_WHITE, COLOR_GREEN);

    OperativaZnac ();
    // for(int i = 0; i < N; i++){
    //     if ((RAM[i] > 16383 || RAM[i] < -16384) || RAM[i] == 0) Error = 1;
    // }

    for(int i = 0; i < N; i++){
        int ErrorCheck = 0;
        for(int j = 0; j < 40; j++){
            int checkError = error[j];
            if (RAM[i] != checkError) ErrorCheck += 1;
        }
        if (ErrorCheck == 40){
            Error = 1;
        }
    }
    refresh ();

    Rendering (NumberItem, CountCommand, Error, indexSymbol, NumberAccumulator,
               NumberСommandСounter);

    getch ();

    endwin ();

    return 0;
}
