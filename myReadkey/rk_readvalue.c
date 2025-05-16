#include "../include/myReadkey.h"

int
rk_readvalue (int *value, int timeout)
{
    char buffer[32] = { 0 };
    size_t pos = 0;
    char c;

    // Сохраняем флаги stdin и переводим его в неблокирующий режим
    int old_flags = fcntl (STDIN_FILENO, F_GETFL, 0);
    if (old_flags == -1)
        return -1;
    fcntl (STDIN_FILENO, F_SETFL, old_flags | O_NONBLOCK);

    // Устанавливаем неканонический режим терминала
    if (rk_mytermregime (1, timeout, 0, 0, 1) != 0)
    {
        fcntl (STDIN_FILENO, F_SETFL, old_flags);
        return -1;
    }

    while (1)
    {
        ssize_t res = read (STDIN_FILENO, &c, 1);
        if (res <= 0)
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
            {
                rk_mytermrestore ();
                fcntl (STDIN_FILENO, F_SETFL, old_flags);
                return -2; // Таймаут
            }
            else
            {
                rk_mytermrestore ();
                fcntl (STDIN_FILENO, F_SETFL, old_flags);
                return -1; // Ошибка
            }
        }

        if (c == '\n' || c == '\r')
        {
            buffer[pos] = '\0';
            break;
        }
        else if ((unsigned char)c == 127)
        { // Backspace (DEL)
            if (pos > 0)
                pos--;
        }
        else if (isdigit (c) && pos < sizeof (buffer) - 1)
        {
            buffer[pos++] = c;
        }
    }

    rk_mytermrestore ();
    fcntl (STDIN_FILENO, F_SETFL, old_flags);
    *value = atoi (buffer);
    return 0;
}
