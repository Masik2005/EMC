#include "../../include/controlDevice.h"

// JUMP
void
Ox28 (int *NumberItem, int operand)
{
    *NumberItem = operand - 1;
}

// JNEG
void
Ox29 (int *NumberItem, int operand, int *NumberAccumulator)
{
    if (*NumberAccumulator < 0)
    {
        *NumberItem = operand - 1;
    }
}

// JZ
void
Ox2A (int *NumberItem, int operand, int *NumberAccumulator)
{
    if (*NumberAccumulator == 0)
    {
        *NumberItem = operand - 1;
    }
}

// HALT
void
Ox2B (int *EXIT)
{
    *EXIT = 0;
}