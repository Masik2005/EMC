#include "../../include/controlDevice.h"

// OR
void
Ox35 (int operand, int *NumberAccumulator)
{
    int nAccum = *NumberAccumulator;
    char *bin1 = decimalToBinary (RAM[operand]);
    char *bin2 = decimalToBinary (nAccum);
    char bin[16];

    for (int i = 0; i < 15; i++)
    {
        if (bin1[i] == '1' || bin2[i] == '1')
        {
            bin[i] = '1';
        }
        else
        {
            bin[i] = '0';
        }
    }
    bin[15] = '\0';
    int rezult = commandBIN_toDEC (bin);
    *NumberAccumulator = rezult;
}

void
Ox3E (int operand, int *NumberAccumulator)
{
    int ZNACENIE = RAM[operand];
    char *ZNACENIE_BIN = decimalToBinary (ZNACENIE);
    char OUTPUT[15];

    for (int i = 0; i < 14; i++)
    {
        OUTPUT[i] = ZNACENIE_BIN[i + 1];
    }
    OUTPUT[14] = ZNACENIE_BIN[0];
    *NumberAccumulator = commandBIN_toDEC (OUTPUT);
}

void
Ox3F (int operand, int *NumberAccumulator)
{
    int ZNACENIE = RAM[operand];
    char *ZNACENIE_BIN = decimalToBinary (ZNACENIE);
    char OUTPUT[15];

    for (int i = 0; i < 14; i++)
    {
        OUTPUT[i + 1] = ZNACENIE_BIN[i];
    }
    OUTPUT[0] = ZNACENIE_BIN[14];
    *NumberAccumulator = commandBIN_toDEC (OUTPUT);
}