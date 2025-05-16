#include "../include/mySimpleComputer.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int
main ()
{
    srand (time (NULL));
    int iterator;
    int otvet;
    int *k = &(otvet);

    // пункт b
    sc_memoryInit ();
    iterator = rand () % 100;
    for (int i = 0; i < iterator; i++)
    {
        int address = rand () % 128;
        int value = (rand () % 16384 * 2) - 16384;
        sc_memorySet (address, value);
    }
    sc_memorySave ("bin/DataBase.dat");
    printRAM ();

    // пункт c
    printf ("\nПопытка ввода недопустмого значения в ячейку ОЗУ, результат "
            "работы функции: %d\n",
            sc_memorySet (0, 2));

    // пункт d
    sc_regSet (0x01, 1);
    sc_regGet (1, k);
    printf ("\nПередан флаг нуля, регист = %d\n", *k);
    sc_regSet (0x02, 1);
    sc_regGet (1, k);
    printf ("Передан флаг переполнения, регист = %d\n", *k);
    sc_regSet (0x04, 1);
    sc_regGet (1, k);
    printf ("Передан флаг отрицания, регист = %d\n", *k);
    sc_regSet (0x08, 1);
    sc_regGet (1, k);
    printf ("Передан флаг перемещения, регист = %d\n", *k);

    // пункт e
    printf ("\nПередан произвольный флаг, результат работы функции = %d\n",
            sc_regSet (0x05, 1));

    // пункт f
    sc_accumulatorInit ();
    sc_accumulatorSet (0);
    sc_accumulatorGet (k);
    printf (
        "\nПередано значение 0 на аккумулятор, значение аккумулятора = %d\n",
        *k);
    sc_accumulatorSet (64);
    sc_accumulatorGet (k);
    printf (
        "Передано значение 64 на аккумулятор, значение аккумулятора = %d\n",
        *k);
    sc_accumulatorSet (127);
    sc_accumulatorGet (k);
    printf (
        "Передано значение 127 на аккумулятор, значение аккумулятора = %d\n",
        *k);

    // пункт g
    printf ("\nПередано значение -1 на аккумулятор, вывод функции = %d\n",
            sc_accumulatorSet (-1));
    printf ("Передано значение 128 на аккумулятор, вывод функции = %d\n",
            sc_accumulatorSet (128));

    // пункт h
    sc_icounterInit ();
    sc_icounterSet (0);
    sc_icounterGet (k);
    printf ("\nПередано значение 0 на счётчик команд, значение счётчка = %d\n",
            *k);
    sc_icounterSet (64);
    sc_icounterGet (k);
    printf ("Передано значение 64 на счётчик команд, значение счётчка = %d\n",
            *k);
    sc_icounterSet (127);
    sc_icounterGet (k);
    printf ("Передано значение 127 на счётчик команд, значение счётчка = %d\n",
            *k);

    // пункт i
    printf ("\nПередано значение -1 на cчётчик команд, вывод функции = %d\n",
            sc_icounterSet (-1));
    printf ("Передано значение 128 на cчётчик команд, вывод функции = %d\n",
            sc_icounterSet (128));

    // пункт j и k
    int value, sign, command, operand;
    printf ("\nПередано: 1, 10, 50, получено: ");
    sc_commandEncode (1, 10, 50, &value);
    printf ("%d\nПередано: %d получено: ", value, value);
    sc_commandDecode (value, &sign, &command, &operand);
    printf ("%d, %d, %d\n", sign, command, operand);

    return 0;
}