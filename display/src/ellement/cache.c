#include "include.h"

int СacheFrequency[13];

char *
append_colon (const char *str)
{ // добавляет : к номеру строки
    size_t len = strlen (str);
    char *new_str = malloc (len + 2);
    if (!new_str)
    {
        return NULL;
    }

    strcpy (new_str, str);
    new_str[len] = ':';
    new_str[len + 1] = '\0';

    return new_str;
}

void
initializingСache ()
{
    for (int i = 0; i < 13; i++)
    {
        СacheFrequency[i] = 0;
    }
}

void
CacheRAMKA ()
{
    attron (COLOR_PAIR (1));
    for (int i = 1; i < 64; i++)
    {
        mvaddch (18, i, ACS_HLINE); // ─
        mvaddch (26, i, ACS_HLINE); // ─
    }
    for (int i = 19; i < 26; i++)
    {
        mvaddch (i, 0, ACS_VLINE);  // │
        mvaddch (i, 64, ACS_VLINE); // │
    }
    mvaddch (18, 0, ACS_ULCORNER);  // ┌
    mvaddch (26, 0, ACS_LLCORNER);  // └
    mvaddch (18, 64, ACS_URCORNER); // ┐
    mvaddch (26, 64, ACS_LRCORNER); // ┘
    attroff (COLOR_PAIR (1));

    attron (COLOR_PAIR (6));
    mvprintw (18, 24, " Kesh processor");
    attroff (COLOR_PAIR (6));
}

int
Cache ()
{

    int str1 = -1, str2 = -1, str3 = -1, str4 = -1, str5 = -1;
    int used[13] = { 0 }; // массив для пометки уже выбранных индексов

    int max_val = -1;
    for (int i = 0; i < 13; i++)
    {
        if (!used[i] && СacheFrequency[i] > max_val)
        {
            max_val = СacheFrequency[i];
            str1 = i;
        }
    }
    used[str1] = 1;

    max_val = -1;
    for (int i = 0; i < 13; i++)
    {
        if (!used[i] && СacheFrequency[i] > max_val)
        {
            max_val = СacheFrequency[i];
            str2 = i;
        }
    }
    used[str2] = 1;

    max_val = -1;
    for (int i = 0; i < 13; i++)
    {
        if (!used[i] && СacheFrequency[i] > max_val)
        {
            max_val = СacheFrequency[i];
            str3 = i;
        }
    }
    used[str3] = 1;

    max_val = -1;
    for (int i = 0; i < 13; i++)
    {
        if (!used[i] && СacheFrequency[i] > max_val)
        {
            max_val = СacheFrequency[i];
            str4 = i;
        }
    }
    used[str4] = 1;

    max_val = -1;
    for (int i = 0; i < 13; i++)
    {
        if (!used[i] && СacheFrequency[i] > max_val)
        {
            max_val = СacheFrequency[i];
            str5 = i;
        }
    }
    used[str5] = 1;

    char *str1_print = append_colon (intToString ((str1 + 1) * 10));
    char *str2_print = append_colon (intToString ((str2 + 1) * 10));
    char *str3_print = append_colon (intToString ((str3 + 1) * 10));
    char *str4_print = append_colon (intToString ((str4 + 1) * 10));
    char *str5_print = append_colon (intToString ((str5 + 1) * 10));

    int block1_start = str1 * 10, block1_finish = block1_start + 10;
    int block2_start = str2 * 10, block2_finish = block2_start + 10;
    int block3_start = str3 * 10, block3_finish = block3_start + 10;
    int block4_start = str4 * 10, block4_finish = block4_start + 10;
    int block5_start = str5 * 10, block5_finish = block5_start + 10;

    attron (COLOR_PAIR (1));
    for (int i = 20; i < 25; i++)
    {
        for (int j = 0; j < 64; j++)
        {
            mvprintw (i, j, "%c", ' ');
        }
    }
    mvprintw (20, 0, "%s", str1_print);
    mvprintw (21, 0, "%s", str2_print);
    mvprintw (22, 0, "%s", str3_print);
    mvprintw (23, 0, "%s", str4_print);
    mvprintw (24, 0, "%s", str5_print);

    // блок 1 печать
    for (int i = block1_start; i < block1_finish; i++)
    {
        if (i < 127)
        {
            mvprintw (20, 6 * (i - block1_start) + 5, "%s", masHEX[i]);
        }
    }

    // блок 2 печать
    for (int i = block2_start; i < block2_finish; i++)
    {
        if (i < 127)
        {
            mvprintw (21, 6 * (i - block2_start) + 5, "%s", masHEX[i]);
        }
    }

    // блок 3 печать
    for (int i = block3_start; i < block3_finish; i++)
    {
        if (i < 127)
        {
            mvprintw (22, 6 * (i - block3_start) + 5, "%s", masHEX[i]);
        }
    }

    // блок 4 печать
    for (int i = block4_start; i < block4_finish; i++)
    {
        if (i < 127)
        {
            mvprintw (23, 6 * (i - block4_start) + 5, "%s", masHEX[i]);
        }
    }

    // блок 5 печать
    for (int i = block5_start; i < block5_finish; i++)
    {
        if (i < 127)
        {
            mvprintw (24, 6 * (i - block5_start) + 5, "%s", masHEX[i]);
        }
    }

    attroff (COLOR_PAIR (1));

    CacheRAMKA ();
    return 0;
}
