#include "../include/mySimpleComputer.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
void
printSeparator ()
{
  printf ("\n--------------------------------------------------\n");
}
int
main ()
{
  srand (time (NULL));
  int iterator;
  int otvet;
  int *k = &(otvet);

  // a
  sc_memoryInit ();
  sc_accumulatorInit ();
  sc_icounterInit ();
  sc_regInit ();

  // b
  RAM[0] = rand () % 128;
  iterator = rand () % 128;
  for (int i = 0; i < iterator; i++)
    {
      int address = rand () % 127;
      int value = (rand () % 32768) - 16384;
      sc_memorySet (address, value);
    }
  sc_memorySave ("mySimpleComputer/DataBase.dat");
  printSeparator ();
  printf ("Содержимое ОЗУ после инициализации и заполнения:\n");
  printRAM ();

  // c
  printSeparator ();
  printf ("Попытка ввода недопустимого значения в ячейку ОЗУ:\n");
  printf ("Результат работы функции sc_memorySet [-16384; 16384]: %d\n",
          sc_memorySet (0, -20000));

  // d
  printSeparator ();
  printf ("Установка и проверка флагов:\n");

  sc_regSet (FLAG_ZERO, 0);
  sc_regGet (FLAG_ZERO, k);
  printf ("Флаг нуля: %d\n", *k);

  sc_regSet (FLAG_OVERFLOW, 1);
  sc_regGet (FLAG_OVERFLOW, k);
  printf ("Флаг переполнения: %d\n", *k);

  sc_regSet (FLAG_MEMORY, 0);
  sc_regGet (FLAG_MEMORY, k);
  printf ("Флаг ошибки выхода за границы памяти: %d\n", *k);

  sc_regSet (FLAG_IGNORE, 1);
  sc_regGet (FLAG_IGNORE, k);
  printf ("Флаг игнорирования тактовых импульсов: %d\n", *k);

  sc_regSet (FLAG_ERROR, 0);
  sc_regGet (FLAG_ERROR, k);
  printf ("Флаг получения неверной команды: %d\n", *k);

  // e
  printSeparator ();
  printf ("Попытка установки произвольного флага:\n");
  printf ("Результат работы функции sc_regSet(0x05, 1): %d\n",
          sc_regSet (0x05, 1));

  // f
  printSeparator ();
  printf ("Работа с аккумулятором:\n");
  sc_accumulatorInit ();
  sc_accumulatorSet (0);
  sc_accumulatorGet (k);
  printf ("Аккумулятор после установки значения 0: %d\n", *k);
  sc_accumulatorSet (64);
  sc_accumulatorGet (k);
  printf ("Аккумулятор после установки значения 64: %d\n", *k);
  sc_accumulatorSet (127);
  sc_accumulatorGet (k);
  printf ("Аккумулятор после установки значения 127: %d\n", *k);

  // g
  printSeparator ();
  printf ("Попытка установки недопустимых значений в аккумулятор:\n");
  printf ("Результат работы функции sc_accumulatorSet(-1): %d\n",
          sc_accumulatorSet (-1));
  printf ("Результат работы функции sc_accumulatorSet(128): %d\n",
          sc_accumulatorSet (128));

  // h
  printSeparator ();
  printf ("Работа с счётчиком команд:\n");
  sc_icounterInit ();
  sc_icounterSet (0);
  sc_icounterGet (k);
  printf ("Счётчик команд после установки значения 0: %d\n", *k);
  sc_icounterSet (64);
  sc_icounterGet (k);
  printf ("Счётчик команд после установки значения 64: %d\n", *k);
  sc_icounterSet (127);
  sc_icounterGet (k);
  printf ("Счётчик команд после установки значения 127: %d\n", *k);

  sc_icounterSet (129);
  sc_icounterGet (k);
  printf ("Счётчик команд после установки значения 129: %d\n", *k);

  //  i
  printSeparator ();
  printf ("Попытка установки недопустимых значений в счётчик команд:\n");
  printf ("Результат работы функции sc_icounterSet(-1): %d\n",
          sc_icounterSet (-1));
  printf ("Результат работы функции sc_icounterSet(128): %d\n",
          sc_icounterSet (128));

  // j
  printSeparator ();
  printf (
      "Декодирование значения произвольной ячейки памяти и аккумулятора:\n");

  int randomAddress = rand () % N;
  randomAddress = 0;
  int cellValue;
  sc_memoryGet (randomAddress, &cellValue);

  int decodedSign, decodedCommand, decodedOperand;
  sc_commandDecode (cellValue, &decodedSign, &decodedCommand, &decodedOperand);

  printf ("Адрес ячейки: %d\n", randomAddress);
  printf ("Декодированное значение ячейки:\n");
  printf ("  Знак: %d\n", decodedSign);
  printf ("  Команда: %d\n", decodedCommand);
  printf ("  Операнд: %d\n", decodedOperand);

  int accumulatorValue;
  sc_accumulatorGet (&accumulatorValue);
  sc_commandDecode (accumulatorValue, &decodedSign, &decodedCommand,
                    &decodedOperand);

  printf ("Декодированное значение аккумулятора:\n");
  printf ("  Знак: %d\n", decodedSign);
  printf ("  Команда: %d\n", decodedCommand);
  printf ("  Операнд: %d\n", decodedOperand);

  // k
  printSeparator ();
  printf ("Кодирование команды и вывод в разных системах счисления:\n");

  int sign = 1;
  int command = 5;
  int operand = 100;
  int encodedValue;

  if (sc_commandEncode (sign, command, operand, &encodedValue) == 0)
    {
      printf ("Закодированное значение команды:\n");
      printf ("  Десятичное: %d\n", encodedValue);
      int hexValue = encodedValue & 0xFFFF;
      printf ("  Шестнадцатеричное: %04X\n", hexValue);
      int octalValue = encodedValue & 0x7FFF;
      printf ("  Восьмеричное: %05o\n", octalValue);
      int binaryValue = encodedValue & 0x7FFF; 
      printf("  Двоичное: ");
      for (int i = 14; i >= 0; i--) { 
        printf("%d", (binaryValue >> i) & 1);
      }
      printf ("\n");
    }
  else
    {
      printf ("Ошибка кодирования команды.\n");
    }

  printSeparator ();
  printf ("Программа завершена.\n");
  return 0;
}