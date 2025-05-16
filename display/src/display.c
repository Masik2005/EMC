#include "../../include/controlDevice.h"
#include "control.h"
#include "ellement/include.h"
#include <stdio.h>

char masHEX[128][6];

void
Rendering (int NumberItem, int CountCommand, int Error, int indexSymbol[],
           int NumberAccumulator, int NumberСommandСounter, int flag_T)
{

    // для того, чтоб передвинуть левее или правее - изменить shift_x в In_Out
    // оформление для клавиатуры в этой же функции
    In_Out (7, indexSymbol);

    Opetariva (NumberItem);
    Format (NumberItem);
    RegisterFlag (NumberItem, Error, flag_T);
    Batery (NumberAccumulator);
    ContCommand (CountCommand, NumberСommandСounter);
    Command (NumberСommandСounter);
    PicturePole (); // поле ввода названия файла
    BigNumbers (NumberItem);
}

int
main ()
{
    int NumberItem = 0;
    int LastNumberItem = 0;
    int CountCommand = 0;
    int Error = 0;

    int NumberAccumulator = 0, NumberСommandСounter = -2;

    int flag_T = 0;

    // для поля in-out
    int indexSymbol[7];
    for (int i = 0; i < 7; i++)
    {
        indexSymbol[i] = -1;
    }
    generateItem (indexSymbol, 7, NumberItem);
    initializingСache ();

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
    // Cache ();

    refresh ();
    int check = 1;
    enum keys key = KEY_UNKNOWN;
    char user_input[MAX_INPUT_LENGTH];

    while (check)
    {
        // передвинуть по необходимости
        // СacheFrequency[((NumberItem) / 10)]++;

        clear ();

        Error = CheckError ();
        Rendering (NumberItem, CountCommand, Error, indexSymbol,
                   NumberAccumulator, NumberСommandСounter, flag_T);
        // Cache ();

        if (rk_readkey (&key) == 0)
        {
            check = EXIT (key);
            MOVING (key, &NumberItem, &LastNumberItem, &CountCommand);
            // Если буква/цифра
            if (key == KEY_LETTER)
            {
                char pressed_char = rk_get_letter ();
                if (pressed_char == 'i')
                {
                    nullMas ();
                    NumberAccumulator = 0;
                    for (int i = 0; i < 7; i++)
                    {
                        indexSymbol[i] = -1;
                    }
                }
                else if (pressed_char == 's')
                {
                    PictureSaveANDLoad ();
                    get_input_string (user_input);
                    create_to_memory_file (user_input);
                    record_to_memory_file (user_input);
                    PictureSaveANDLoadReturn ();
                }
                else if (pressed_char == 'l')
                {
                    PictureSaveANDLoad ();
                    get_input_string (user_input);
                    load_to_memory_file (user_input);
                    PictureSaveANDLoadReturn ();
                }
                else if (pressed_char == 'r')
                {
                    enum keys r_key = KEY_UNKNOWN;
                    int running = 1;

                    while (running)
                    {
                        ALU (&NumberItem, &NumberAccumulator, &running);
                        CU (&NumberItem);
                        Rendering (NumberItem, CountCommand, Error,
                                   indexSymbol, NumberAccumulator,
                                   NumberСommandСounter, flag_T);
                        //Cache ();
                        mvprintw (27, 0, "            ");
                        mvprintw (27, 0, "WORK ALU");
                        refresh ();

                        if (rk_readkey (&r_key) == 0)
                        {
                            if (r_key == KEY_ESC)
                            {
                                running = 0;
                                break;
                            }
                        }
                        CountCommand++;
                    }
                }
            }
            else if (key == 7)
            { // enter
                load_value (NumberItem, &Error);
                generateItem (indexSymbol, 7, NumberItem);
                Error = CheckError ();
            }
            else if (key == KEY_F5)
            {
                PictureSaveANDLoad ();
                get_input_string (user_input);
                PictureSaveANDLoadReturn ();
                NumberAccumulator = DEC_char_to_int_15bit (user_input);
            }
            else if (key == KEY_F6)
            {
                PictureSaveANDLoad ();
                get_input_string (user_input);
                PictureSaveANDLoadReturn ();
                NumberСommandСounter = DEC_char_to_int_7bit (user_input);
                if (NumberСommandСounter == -1)
                {
                    Error = 1;
                }
            }
        }
        refresh ();
    }

    endwin ();

    return 0;
}
