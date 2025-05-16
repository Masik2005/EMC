#include "../include/myReadkey.h"

int
rk_mytermregime (int regime, int vtime, int vmin, int echo, int sigint)
{
    struct termios tattr;

    if (tcgetattr (STDIN_FILENO, &tattr) != 0)
    {
        perror ("tcgetattr error");
        return -1;
    }

    if (regime)
    {
        // Установка неканонического режима
        tattr.c_lflag &= ~(ICANON);
        tattr.c_cc[VTIME] = vtime;
        tattr.c_cc[VMIN] = vmin;

        if (!echo)
            tattr.c_lflag &= ~(ECHO);
        else
            tattr.c_lflag |= ECHO;

        if (!sigint)
            tattr.c_lflag &= ~(ISIG);
        else
            tattr.c_lflag |= ISIG;
    }
    else
    {
        // Возврат в канонический режим
        tattr.c_lflag |= ICANON;
        tattr.c_lflag |= ECHO;
    }

    if (tcsetattr (STDIN_FILENO, TCSANOW, &tattr) != 0)
    {
        perror ("tcsetattr error");
        return -1;
    }
    return 0;
}