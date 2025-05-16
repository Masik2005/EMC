#include "../../include/controlDevice.h"

int
rk_kbhit ()
{
    struct timeval tv = { 0L, 0L };
    fd_set fds;
    FD_ZERO (&fds);
    FD_SET (STDIN_FILENO, &fds);

    return select (STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0;
}

void
recalculation ()
{
    for (int i = 0; i < N; i++)
    {
        char *bin = decimalToBinary (RAM[i]);

        masHEX[i][0] = (RAM[i] < 0) ? '-' : '+';

        char a[7], b[7];
        for (int j = 0; j < 7; j++)
        {
            a[j] = bin[j + 1];
            b[j] = bin[j + 8];
        }

        char hex1[3], hex2[3];
        bin_to_hex (a, hex1);
        bin_to_hex (b, hex2);

        masHEX[i][1] = hex1[0];
        masHEX[i][2] = hex1[1];
        masHEX[i][3] = hex2[0];
        masHEX[i][4] = hex2[1];
    }
}

void
CU (int *numberItem)
{
    if (*numberItem < 127)
    {
        (*numberItem)++;
    }
    else
    {
        (*numberItem) = 0;
    }
}

int
ALU (int *numberItem, int *NumberAccumulator, int *exit)
{
    CleanDispl ();
    char commandCHAR[3], operandCHAR[3];
    commandCHAR[0] = masHEX[*numberItem][1];
    commandCHAR[1] = masHEX[*numberItem][2];
    operandCHAR[0] = masHEX[*numberItem][3];
    operandCHAR[1] = masHEX[*numberItem][4];
    commandCHAR[2] = '\0';
    operandCHAR[2] = '\0';
    int command = hexCommandToInt (commandCHAR); // номер комманда в дек
    int operand = hexCommandToInt (operandCHAR); // то, что обрабатываем

    switch (command)
    {
    case 1: Ox01 (); break;
    case 10: Ox0A (operand); break;
    case 11: Ox0B (operand); break;
    case 20: Ox14 (NumberAccumulator, operand); break;
    case 21: Ox15 (NumberAccumulator, operand); break;
    case 30: Ox1E (NumberAccumulator, operand); break;
    case 31: Ox1F (NumberAccumulator, operand); break;
    case 32: Ox20 (NumberAccumulator, operand); break;
    case 33: Ox21 (NumberAccumulator, operand); break;
    case 40: Ox28 (numberItem, operand); break;
    case 41: Ox29 (numberItem, operand, NumberAccumulator); break;
    case 42: Ox2A (numberItem, operand, NumberAccumulator); break;
    case 43: Ox2B (exit); break;
    case 62: Ox3E (operand, NumberAccumulator); break;
    case 63: Ox3F (operand, NumberAccumulator); break;
    }
    recalculation ();
    return 0;
}