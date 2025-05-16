#include "../include/myReadkey.h"

int
rk_readkey (enum keys *key)
{
    char buf[8] = { 0 };
    int num_read;

    // Настраиваем терминал (неканонический режим, без эха)
    if (rk_mytermregime (1, 0, 1, 0, 0) != 0)
    {
        return -1;
    }

    num_read = read (STDIN_FILENO, buf, sizeof (buf));

    // Восстанавливаем терминал (канонический режим с эхом)
    if (rk_mytermregime (0, 0, 0, 0, 0) != 0)
    {
        return -1;
    }

    if (num_read <= 0)
    {
        *key = KEY_UNKNOWN;
        key_extra_info.letter = '\0';
        return -1;
    }

    // Обработка одиночных символов
    if (num_read == 1)
    {
        if (buf[0] == '\r' || buf[0] == '\n')
        {
            *key = KEY_ENTER;
            key_extra_info.letter = '\0';
        }
        else if (buf[0] == 27)
        { // ESC
            *key = KEY_ESC;
            key_extra_info.letter = '\0';
        }
        else if (buf[0] >= 32 && buf[0] <= 126)
        {
            *key = KEY_LETTER;
            key_extra_info.letter = buf[0]; // Сохраняем символ
        }
        else
        {
            *key = KEY_UNKNOWN;
            key_extra_info.letter = '\0';
        }
    }
    // Обработка escape-последовательностей
    else if (num_read >= 3)
    {
        key_extra_info.letter
            = '\0'; // Для специальных клавиш символ не сохраняем

        if (strncmp (buf, "\x1B[15~", 5) == 0)
        {
            *key = KEY_F5;
        }
        else if (strncmp (buf, "\x1B[17~", 5) == 0)
        {
            *key = KEY_F6;
        }
        else if (strncmp (buf, "\x1B[A", 3) == 0)
        {
            *key = KEY_UP;
        }
        else if (strncmp (buf, "\x1B[B", 3) == 0)
        {
            *key = KEY_DOWN;
        }
        else if (strncmp (buf, "\x1B[C", 3) == 0)
        {
            *key = KEY_RIGHT;
        }
        else if (strncmp (buf, "\x1B[D", 3) == 0)
        {
            *key = KEY_LEFT;
        }
        else
        {
            *key = KEY_UNKNOWN;
        }
    }
    else
    {
        *key = KEY_UNKNOWN;
        key_extra_info.letter = '\0';
    }

    return 0;
}

char
rk_get_letter ()
{
    return key_extra_info.letter;
}

void
rk_clear_letter ()
{
    key_extra_info.letter = '\0';
}