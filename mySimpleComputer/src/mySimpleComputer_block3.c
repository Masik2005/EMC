#include "../../include/mySimpleComputer.h"
#include "variable.h"

int
sc_commandValidate (int command)
{

    if (command < 0 || command > MAX_COMMAND)
    {
        return -1;
    }
    return 0;
}

int
sc_commandEncode (int sign, int command, int operand, int *value)
{
    if ((sign != 0 && sign != 1) || sc_commandValidate (command) == -1
        || operand < 0 || operand > MAX_OPERAND)
    {
        return -1;
    }

    *value = (sign << (COMMAND_BITS + OPERAND_BITS))
             | (command << OPERAND_BITS) | operand;

    return 0;
}

int
sc_commandDecode (int value, int *sign, int *command, int *operand)
{

    *sign = (value >> (COMMAND_BITS + OPERAND_BITS)) & 1;
    *command = (value >> OPERAND_BITS) & (MAX_COMMAND);
    *operand = (value) & (MAX_OPERAND);

    if (sc_commandValidate (*command) == -1 || *operand < 0
        || *operand > MAX_OPERAND)
    {
        return -1;
    }

    return 0;
}
