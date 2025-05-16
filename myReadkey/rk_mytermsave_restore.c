#include "../include/myReadkey.h"

static struct termios saved_attributes;

int
rk_mytermsave (void)
{
    if (tcgetattr (STDIN_FILENO, &saved_attributes) != 0)
    {
        perror ("tcgetattr");
        return -1;
    }
    return 0;
}

int
rk_mytermrestore (void)
{
    if (tcsetattr (STDIN_FILENO, TCSANOW, &saved_attributes) != 0)
    {
        perror ("tcsetattr");
        return -1;
    }
    return 0;
}