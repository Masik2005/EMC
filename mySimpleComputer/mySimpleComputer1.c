#include "../include/mySimpleComputer.h"

int flags = 0;            // Регистр флагов
int Accumulator = 0;      // Аккумулятор
int CounterForComand = 0; // Счетчик команд
int RAM[N];

void
printRAM ()
{
  for (int i = 0; i < N; i++)
    {
      if (i % 8 == 0)
        {
          printf ("\n");
        }
      printf ("%d ", RAM[i]);
    }
  printf ("\n");
}

int
sc_memoryInit (void)
{
  for (int i = 0; i < N; i++)
    {
      RAM[i] = 0;
    }
  return 0;
}

int
sc_memorySet (int address, int value)
{
  if (address < 0 || address >= N)
    {
      sc_regSet (FLAG_MEMORY, 1); // Устанавливаем флаг ошибки памяти
      return -1;
    }
  if (!(value >= MIN_VALUE && value <= MAX_VALUE))
    {
      sc_regSet (FLAG_MEMORY, 1); // Ошибка из-за выхода за границы
      return -1;
    }
  RAM[address] = value;
  return 0;
}

int
sc_memoryGet (int address, int *value)
{
  if (address < 0 || address >= N)
    {
      sc_regSet (FLAG_MEMORY, 1); // Устанавливаем флаг ошибки памяти
      return -1;
    }
  *value = RAM[address];
  return 0;
}

int
sc_memorySave (char *filename)
{
  FILE *output = fopen (filename, "wb");
  if (output == NULL)
    {
      printf ("Error opening file\n");
      return -1;
    }
  fwrite (RAM, sizeof (int), N, output);
  fclose (output);
  return 0;
}

int
sc_memoryLoad (char *filename)
{
  FILE *input = fopen (filename, "rb");
  if (input == NULL)
    {
      printf ("Error opening file\n");
      return -1;
    }
  fread (RAM, sizeof (int), N, input);
  fclose (input);
  return 0;
}
