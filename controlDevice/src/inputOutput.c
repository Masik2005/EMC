#include "../../include/controlDevice.h"

void
CleanDispl ()
{
    char mas[60];
    for (int i = 0; i < 59; i++)
    {
        mas[i] = ' ';
    }
    mas[59] = '\0';
    mvprintw (28, 0, "%s", mas);
}

// CPUINFO
void
Ox01 ()
{
    mvprintw (28, 0, "Pervoikin Maksim, IP-315");
}

// READ
void
Ox0A (int operand)
{
    int n = 0;
    load_value (operand, &n);
}

// WRITE
void
Ox0B (int operand)
{
    char value[3];
    value[0] = masHEX[operand][3];
    value[1] = masHEX[operand][4];
    value[2] = '\0';
    // mvprintw (28, 0, "Значение ячейки:");
    mvprintw (28, 0, "Znachenie yheki:");
    mvprintw (28, 17, "%s", value);
}