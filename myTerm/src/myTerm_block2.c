#include "../../include/myTerm.h"
#include "variable.h"

// Глобальные переменные

extern int RAM[N];
int flagsMyTerm = 0;
int AccumulatorMyTerm = 0;
int CounterForComandMyTerm = 0;
int history_index = 0;
char history[MAX_HISTORY][50];

// Функция для печати ячейки памяти
void
printCellMyTerm (int address, enum colors fg, enum colors bg)
{
    if (address < 0 || address >= N)
    {
        fprintf (stderr, "Error: Invalid address: %d\n", address);
        return;
    }

    int value = RAM[address];
    int sign
        = (value >> (COMMAND_BITS + OPERAND_BITS)) & ((1 << SIGN_BITS) - 1);
    int instruction = (value >> OPERAND_BITS) & ((1 << COMMAND_BITS) - 1);
    int operand = value & ((1 << OPERAND_BITS) - 1);

    printf ("\033[%d;%dm", fg, bg + 10);
    printf ("Address: %03d | Value (raw): %05d | Sign: %d | Instruction: %02d "
            "| Operand: %03d\n",
            address, value, sign, instruction, operand);
    printf ("\033[0m");
}

// Функция для печати флагов
void
printFlagsMyTerm (void)
{
    printf ("\033[10;5H");
    printf ("Flags: ");

    if (flagsMyTerm & FLAG_ZERO)
        printf ("Z");
    else
        printf ("_");
    if (flagsMyTerm & FLAG_OVERFLOW)
        printf ("O");
    else
        printf ("_");
    if (flagsMyTerm & FLAG_NEGATIVE)
        printf ("N");
    else
        printf ("_");
    if (flagsMyTerm & FLAG_CARRY)
        printf ("C");
    else
        printf ("_");

    printf ("\033[0m");
}

// Функция для печати декодированной команды
void
printDecodedCommandMyTerm (int value)
{
    printf ("\033[15;5H");
    printf ("Decimal: %d\n", value);

    printf ("\033[16;5H");
    printf ("Octal: %o\n", value);

    printf ("\033[17;5H");
    printf ("Hexadecimal: %X\n", value);

    printf ("\033[18;5H");
    printf ("Binary: ");

    for (int i = sizeof (int) * 8 - 1; i >= 0; i--)
    {
        printf ("%d", (value >> i) & 1);
    }

    printf ("\n");
    printf ("\033[0m");
}

// Функция для печати аккумулятора
void
printAccumulatorMyTerm (void)
{
    printf ("\033[3;5H");
    printf ("Accumulator:\n");
    printf ("Decimal: %d\n", AccumulatorMyTerm);
    printf ("Hexadecimal: %X\n", AccumulatorMyTerm);
    printf ("\033[0m");
}

// Функция для печати счетчиков
void
printCountersMyTerm (void)
{
    printf ("\033[4;5H");
    printf ("Command Counter:\n");
    printf ("Decimal: %d\n", CounterForComandMyTerm);
    printf ("Hexadecimal: %X\n", CounterForComandMyTerm);
    printf ("\033[0m");
}

// Функция для печати терминала
void
printTerm (int address, int input)
{
    char output[50];

    if (input)
    {
        sprintf (output, "Address: %d > ", address);
    }
    else
    {
        sprintf (output, "Address: %d Value: %d", address, RAM[address]);
    }

    strncpy (history[history_index], output, sizeof (history[0]));
    history[history_index][sizeof (history[0]) - 1] = '\0';
    history_index = (history_index + 1) % MAX_HISTORY;

    printf ("\033[H\033[J");

    for (int i = 0; i < MAX_HISTORY; i++)
    {
        int index = (history_index + i) % MAX_HISTORY;
        printf ("%s\n", history[index]);
    }

    printf ("\033[0;0H");
}

// Функция для печати команды
void
printCommand (void)
{
    int command = RAM[CounterForComandMyTerm];
    int isValid = (command >= 0 && command < N);

    printf ("\033[10;5H");

    if (!isValid)
    {
        printf ("! ");
    }

    printf ("Command: %d (Hex: %X)\n", command, command);
    printf ("\033[0m");
}