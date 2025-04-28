#include "../../include/mySimpleComputer.h"
#include "variable.h"

int FlagRegister[REG_COUNT];

int
sc_regInit (void)
{
    for (int i = 0; i < REG_COUNT; ++i)
    {
        FlagRegister[i] = 0;
    }
    return 0;
}

int
sc_regSet (int registers, int value)
{
    flags = 0;
    if (registers != FLAG_ZERO && registers != FLAG_OVERFLOW
        && registers != FLAG_NEGATIVE && registers != FLAG_CARRY)
        return -1;
    if (value)
        flags |= registers;
    else
        flags &= ~registers;

    return 0;
}

int
sc_regGet (int registers, int *value)
{
    if (registers < 0 || registers >= REG_COUNT)
        return INVALID_REGISTR;
    if (value == NULL)
        return -1;
    //*value = FlagRegister[registers];
    *value = flags;
    return 0;
}

int
sc_accumulatorInit (void)
{
    Accumulator = 0;
    return 0;
}

int
sc_accumulatorSet (int value)
{
    if (value < 0 || value >= N)
        return -1;
    Accumulator = value;
    return 0;
}

int
sc_accumulatorGet (int *value)
{
    if (value == NULL)
        return -1;
    *value = Accumulator;
    return 0;
}

int
sc_icounterInit (void)
{
    CounterForComand = 0;
    return 0;
}

int
sc_icounterSet (int value)
{
    if (value < 0 || value >= N)
        return -1;
    CounterForComand = value;
    return 0;
}

int
sc_icounterGet (int *value)
{
    if (value == NULL)
        return -1;
    *value = CounterForComand;
    return 0;
}
