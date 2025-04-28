#include "../../include/mySimpleComputer.h"
#include "variable.h"

int flags = 0;            // Регистр флагов
int Accumulator = 0;      // Аккумулятор
int CounterForComand = 0; // Счетчик команд
int RAM[N];

void
printRAM ()
{
    for (int i = 0; i < N; i++)
    {
        if (i % 10 == 0)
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
    if (value >= -16384 && value < 16384)
    {
        RAM[address] = value;
    }
    else
    {
        return -1;
    }
    return 0;
}

int
sc_memoryGet (int address, int *value)
{
    if (address < 0 || address >= N)
    {
        return -1;
    }
    else
    {
        *value = RAM[address];
    }
    return 0;
}

int
sc_memorySave (char *filename)
{
    FILE *output = NULL;
    output = fopen (filename, "wb");
    if (output == NULL)
    {
        // printf ("Error opening file");
        return -1;
    }
    else
    {
        for (int i = 0; i < N; i++)
        {
            fwrite (&RAM[i], sizeof (int), 1, output);
        }
        fclose (output);
    }
    return 0;
}

int
sc_memoryLoad (char *filename)
{
    FILE *input = NULL;
    input = fopen (filename, "rb");
    if (input == NULL)
    {
        // printf ("Error opening file");
        return -1;
    }
    else
    {
        for (int i = 0; i < N; i++)
        {
            fread (&RAM[i], sizeof (int), 1, input);
        }
        fclose (input);
    }
    return 0;
}
