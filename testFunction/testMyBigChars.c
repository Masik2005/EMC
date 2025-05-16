#include "../include/myBigChars.h"

void
test_bc_bigcharwrite ()
{
    int bigchars[4] = { 0 };

    // Рисуем Т
    for (int j = 0; j < 7; j++)
    {
        bc_setbigcharpos (bigchars, 0, j, 1);
    }

    for (int i = 1; i < 8; i++)
    {
        bc_setbigcharpos (bigchars, i, 3, 1);
    }

    // Рисуем цифру 0
    for (int i = 1; i < 7; i++)
    {
        bc_setbigcharpos (bigchars + 2, i, 0, 1);
        bc_setbigcharpos (bigchars + 2, i, 6, 1);
    }
    for (int j = 1; j < 6; j++)
    {
        bc_setbigcharpos (bigchars + 2, 0, j, 1);
        bc_setbigcharpos (bigchars + 2, 7, j, 1);
    }

    int fd
        = open ("myBigChars/bin/file.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        perror ("Error opening file");
        return;
    }

    if (bc_bigcharwrite (fd, bigchars, 2) == 0)
    {
        printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
test_bc_bigcharread ()
{
    int bigchars[4] = { 0 };
    int count;

    int fd = open ("myBigChars/bin/file.dat", O_RDONLY);
    if (fd < 0)
    {
        perror ("Error opening file");
        return;
    }

    if (bc_bigcharread (fd, bigchars, 2, &count) == 0)
    {
        printf ("SUCCESS считано: %d\n", count);
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);

    // Выводим считанные Т и 0
    bc_printbigchar (bigchars, 10, 5, WHITE, BLACK);
    bc_printbigchar (bigchars + 2, 20, 5, WHITE, BLACK);
}

int
main ()
{

#ifdef BSSTRLEN
    int myFunction = 0, defualtFunction = 0;
    char *str = "123456789";
    myFunction += bc_strlen (str);
    defualtFunction += strlen (str);
    str = "HelLo WoRlD!!";
    myFunction += bc_strlen (str);
    defualtFunction += strlen (str);
    if (myFunction == defualtFunction)
    {
        printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }
#endif

#ifdef BSPRINTA
    char *str2 = "Hello\n";
    bc_printA (str2);
#endif

#ifdef BCBOX
    bc_box (0, 0, 10, 40, GREEN, RED, "My Header", WHITE, BLUE);
#endif

#ifdef BCSETBIGCHARSPOS
    int mas[2] = { 0 };
    for (int i = 1; i < 7; i++)
    {
        bc_setbigcharpos (mas, i, 0, 1);
        bc_setbigcharpos (mas, i, 6, 1);
    }
    for (int j = 1; j < 6; j++)
    {
        bc_setbigcharpos (mas, 0, j, 1);
        bc_setbigcharpos (mas, 7, j, 1);
    }
    bc_printbigchar (mas, 5, 5, CYAN, BLUE);
#endif

#ifdef BCBIGCHARSWRITE
    test_bc_bigcharwrite ();
#endif

#ifdef BCBIGCHARREAD
    test_bc_bigcharread ();
#endif
}