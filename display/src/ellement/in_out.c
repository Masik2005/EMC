#include "include.h"

int Item = 0;

int
comp (const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

void
generateItem (int mas[], int k, int NumberItem)
{
    if (Item == k)
    {
        Item = 0;
    }
    mas[Item] = NumberItem;
    Item++;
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
        if (indexSymbol[i] != -1)
        {
            char *indexSymbolChar = intToString (indexSymbol[i]);
            int length = strlen (indexSymbolChar);
            mvprintw (19 + i, 0 + shift_x, "%s", indexSymbolChar);
            mvprintw (19 + i, length + shift_x, "<");
            mvprintw (19 + i, 5 + shift_x, "%s", masHEX[indexSymbol[i]]);
        }
    }
    RamkaIN_OUT (shift_x);

    keyboard (shift_x);
}

void
PicturePole (void)
{
    attron (COLOR_PAIR (1));
    mvprintw (27, 0, "Pole vvoda:");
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

void
get_input_string (char *buffer)
{
    // Сохраняем текущие настройки терминала
    int prev_echo = echo ();
    int prev_cbreak = cbreak ();
    int prev_keypad = keypad (stdscr, TRUE);
    int prev_cursor = curs_set (1); // Сохраняем состояние курсора

    // Сохраняем текущие цветовые атрибуты
    int prev_attrs = getattrs (stdscr);

    // Устанавливаем свои настройки
    attron (COLOR_PAIR (7));
    noecho ();
    cbreak ();
    keypad (stdscr, TRUE);
    curs_set (1); // Делаем курсор видимым для ввода

    int ch;
    int pos = 0;
    buffer[0] = '\0';

    move (INPUT_Y, INPUT_X);
    refresh ();

    while (1)
    {
        ch = getch ();

        if (ch == '\n' || ch == '\r' || ch == KEY_ENTER)
        {
            buffer[pos] = '\0';
            break;
        }
        else if (ch == 27)
        { // ESC
            buffer[0] = '\0';
            break;
        }
        else if (ch == KEY_BACKSPACE || ch == 127 || ch == '\b')
        {
            if (pos > 0)
            {
                pos--;
                mvaddch (INPUT_Y, INPUT_X + pos, ' ');
                move (INPUT_Y, INPUT_X + pos);
                refresh ();
            }
        }
        else if (pos < MAX_INPUT_LENGTH - 1 && isprint (ch))
        {
            buffer[pos] = ch;
            mvaddch (INPUT_Y, INPUT_X + pos, ch);
            pos++;
            refresh ();
        }
    }

    // Восстанавливаем настройки терминала
    if (prev_echo)
        echo ();
    else
        noecho ();
    if (prev_cbreak)
        cbreak ();
    else
        nocbreak ();
    keypad (stdscr, prev_keypad);
    curs_set (prev_cursor);

    // Восстанавливаем цветовые атрибуты
    attroff (COLOR_PAIR (7));
    attrset (prev_attrs);

    // Очищаем буфер ввода
    flushinp ();

    // Восстанавливаем специальный режим терминала
    rk_mytermregime (1, 0, 1, 0, 0);
}
