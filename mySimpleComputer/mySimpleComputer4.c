#include "../include/mySimpleComputer.h"

void
printCell (int address) // Функция для вывода содержимого ячейки памяти по
                        // указанному адресу
{
  if (address < 0 || address >= N)
    {
      fprintf (stderr, "Error: Invalid address: %d\n", address);
      return;
    }
  int value = RAM[address];
  int sign = (value >> (COMMAND_BITS + OPERAND_BITS)) & ((1 << SIGN_BITS) - 1);
  int instruction = (value >> OPERAND_BITS) & ((1 << COMMAND_BITS) - 1);
  int operand = value & ((1 << OPERAND_BITS) - 1);
  printf ("Address: %03d | Value (raw): %05d | Sign: %d | Instruction: %02d | "
          "Operand: %03d\n",
          address, value, sign, instruction, operand);
}

void
printFlags ()
{
  printf ("Флаги: ");
  printf ("%c ", (flags & FLAG_ZERO) ? '0' : '_');
  printf ("%c ", (flags & FLAG_OVERFLOW) ? 'P' : '_');
  printf ("%c ", (flags & FLAG_MEMORY) ? 'M' : '_');
  printf ("%c ", (flags & FLAG_IGNORE) ? 'T' : '_');
  printf ("%c\n", (flags & FLAG_ERROR) ? 'E' : '_');
}
// Функция для вывода переданного значения в разных системах счисления
void
printDecodedCommand (int value)
{
  printf ("Decimal: %d\n", value);
  printf ("Octal: %o\n", value);
  printf ("Hexadecimal: %X\n", value);

  printf ("Binary: ");
  for (int i = sizeof (int) * 8 - 1; i >= 0; i--)
    {
      printf ("%d", (value >> i) & 1);
    }
  printf ("\n");
}

// Функция для вывода значения аккумулятора
void
printAccumulator (void)
{
  printf ("Accumulator: %d\n", Accumulator);
}

// Функция для вывода значения счетчика команд
void
printCounters (void)
{
  printf ("Comand Counter: %d\n", CounterForComand);
}
