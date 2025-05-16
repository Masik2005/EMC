#include "../../include/controlDevice.h"

// LOAD
void
Ox14 (int *NumberAccumulator, int operand)
{
    *NumberAccumulator = RAM[operand];
}

// STORE
void
Ox15 (int *NumberAccumulator, int operand)
{
    RAM[operand] = *NumberAccumulator;
}