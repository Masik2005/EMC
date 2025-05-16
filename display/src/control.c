#include "control.h"

int
EXIT (enum keys k)
{
    if (k == KEY_ESC)
    {
        return 0;
    }
    return 1;
}

void
MOVING (enum keys a, int *NumberItem, int *LastNumberItem, int *CountCommand)
{
    if (a == KEY_RIGHT)
    {
        if (*NumberItem < 127)
        {
            *(LastNumberItem) = *(NumberItem);
            (*NumberItem)++;
            (*CountCommand)++;
        }
    }
    else if (a == KEY_LEFT)
    {
        if (*NumberItem > 0)
        {
            *(LastNumberItem) = *(NumberItem);
            (*NumberItem)--;
            (*CountCommand)++;
        }
    }
    else if (a == KEY_DOWN)
    {
        if (*NumberItem + 10 <= 127)
        {
            *(LastNumberItem) = *(NumberItem);
            (*NumberItem) += 10;
            (*CountCommand)++;
        }
    }
    else if (a == KEY_UP)
    {
        if (*NumberItem - 10 >= 0)
        {
            *(LastNumberItem) = *(NumberItem);
            (*NumberItem) -= 10;
            (*CountCommand)++;
        }
    }
}
