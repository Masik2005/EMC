#include "font.h"
#include "../../include/myBigChars.h"

void
index_0 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "0"
    for (int i = 1; i < 7; i++)
    {
        bc_setbigcharpos (bigchars, i, 0, 1);
        bc_setbigcharpos (bigchars, i, 6, 1);
    }
    for (int j = 1; j < 6; j++)
    {
        bc_setbigcharpos (bigchars, 0, j, 1);
        bc_setbigcharpos (bigchars, 7, j, 1);
    }

    int fd = open ("myBigChars/bin/0.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 0: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_1 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "1"
    for (int i = 0; i < 8; i++)
    {
        bc_setbigcharpos (bigchars, i, 3, 1);
    }

    int fd = open ("myBigChars/bin/1.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 1: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_2 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "2"
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 0, j, 1);
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 7, j, 1);
    for (int i = 1; i < 4; i++)
        bc_setbigcharpos (bigchars, i, 6, 1);
    for (int i = 4; i < 7; i++)
        bc_setbigcharpos (bigchars, i, 0, 1);
    bc_setbigcharpos (bigchars, 3, 3, 1);

    int fd = open ("myBigChars/bin/2.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 2: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_3 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "3"
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 0, j, 1);
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 7, j, 1);
    for (int i = 0; i < 8; i++)
        bc_setbigcharpos (bigchars, i, 6, 1);
    for (int i = 0; i < 8; i += 7)
    {
        for (int j = 1; j < 6; j++)
            bc_setbigcharpos (bigchars, i, j, 1);
    }
    bc_setbigcharpos (bigchars, 3, 3, 1);

    int fd = open ("myBigChars/bin/3.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 3: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_4 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "4"
    for (int i = 0; i < 8; i++)
        bc_setbigcharpos (bigchars, i, 5, 1);
    for (int i = 0; i < 4; i++)
        bc_setbigcharpos (bigchars, i, 0, 1);
    for (int j = 0; j < 6; j++)
        bc_setbigcharpos (bigchars, 4, j, 1);

    int fd = open ("myBigChars/bin/4.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 4: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_5 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "5"
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 0, j, 1);
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 7, j, 1);
    for (int i = 1; i < 4; i++)
        bc_setbigcharpos (bigchars, i, 0, 1);
    for (int i = 4; i < 7; i++)
        bc_setbigcharpos (bigchars, i, 6, 1);
    bc_setbigcharpos (bigchars, 3, 3, 1);

    int fd = open ("myBigChars/bin/5.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 5: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_6 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "6"
    for (int i = 1; i < 7; i++)
        bc_setbigcharpos (bigchars, i, 0, 1);
    for (int j = 1; j < 7; j++)
        bc_setbigcharpos (bigchars, 0, j, 1);
    for (int j = 1; j < 7; j++)
        bc_setbigcharpos (bigchars, 7, j, 1);
    for (int i = 4; i < 7; i++)
        bc_setbigcharpos (bigchars, i, 6, 1);
    bc_setbigcharpos (bigchars, 3, 3, 1);

    int fd = open ("myBigChars/bin/6.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 6: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_7 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "7"
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 0, j, 1);
    for (int i = 0; i < 8; i++)
        bc_setbigcharpos (bigchars, i, 6, 1);

    int fd = open ("myBigChars/bin/7.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 7: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_8 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "8"
    for (int i = 0; i < 8; i++)
    {
        bc_setbigcharpos (bigchars, i, 0, 1);
        bc_setbigcharpos (bigchars, i, 6, 1);
    }
    for (int j = 1; j < 6; j++)
    {
        bc_setbigcharpos (bigchars, 0, j, 1);
        bc_setbigcharpos (bigchars, 7, j, 1);
        bc_setbigcharpos (bigchars, 3, j, 1);
    }

    int fd = open ("myBigChars/bin/8.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 8: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_9 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "9"
    for (int i = 0; i < 8; i++)
        bc_setbigcharpos (bigchars, i, 6, 1);
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 0, j, 1);
    for (int j = 1; j < 6; j++)
        bc_setbigcharpos (bigchars, 7, j, 1);
    for (int i = 1; i < 4; i++)
        bc_setbigcharpos (bigchars, i, 0, 1);
    bc_setbigcharpos (bigchars, 3, 3, 1);

    int fd = open ("myBigChars/bin/9.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 9: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_10 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "A"
    for (int i = 0; i < 8; i++)
    {
        bc_setbigcharpos (bigchars, i, 0, 1);
        bc_setbigcharpos (bigchars, i, 6, 1);
    }
    for (int j = 1; j < 6; j++)
    {
        bc_setbigcharpos (bigchars, 0, j, 1);
        bc_setbigcharpos (bigchars, 4, j, 1);
    }

    int fd
        = open ("myBigChars/bin/10.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 11: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_11 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "B"
    for (int i = 0; i < 8; i++)
    {
        bc_setbigcharpos (bigchars, i, 0, 1);
        bc_setbigcharpos (bigchars, i, 8, 1);
    }

    for (int j = 1; j < 6; j++)
    {
        bc_setbigcharpos (bigchars, 0, j, 1);
        bc_setbigcharpos (bigchars, 7, j, 1);
        bc_setbigcharpos (bigchars, 3, j, 1);
    }
    bc_setbigcharpos (bigchars, 1, 6, 1);
    bc_setbigcharpos (bigchars, 2, 6, 1);
    bc_setbigcharpos (bigchars, 4, 6, 1);
    bc_setbigcharpos (bigchars, 5, 6, 1);
    bc_setbigcharpos (bigchars, 6, 6, 1);

    int fd
        = open ("myBigChars/bin/11.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 11: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_12 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "C"
    for (int j = 1; j < 7; j++)
        bc_setbigcharpos (bigchars, 0, j, 1);
    for (int j = 1; j < 7; j++)
        bc_setbigcharpos (bigchars, 7, j, 1);
    for (int i = 1; i < 7; i++)
        bc_setbigcharpos (bigchars, i, 0, 1);

    int fd
        = open ("myBigChars/bin/12.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 12: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_13 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "D"
    for (int i = 0; i < 8; i++)
        bc_setbigcharpos (bigchars, i, 0, 1);
    for (int j = 1; j < 6; j++)
        bc_setbigcharpos (bigchars, 0, j, 1);
    for (int j = 1; j < 6; j++)
        bc_setbigcharpos (bigchars, 7, j, 1);
    for (int i = 1; i < 7; i++)
        bc_setbigcharpos (bigchars, i, 6, 1);

    int fd
        = open ("myBigChars/bin/13.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 13: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_14 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "E"
    for (int i = 0; i < 8; i++)
        bc_setbigcharpos (bigchars, i, 0, 1);
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 0, j, 1);
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 3, j, 1);
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 7, j, 1);

    int fd
        = open ("myBigChars/bin/14.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 14: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_15 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "F"
    for (int i = 0; i < 8; i++)
        bc_setbigcharpos (bigchars, i, 0, 1);
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 0, j, 1);
    for (int j = 0; j < 7; j++)
        bc_setbigcharpos (bigchars, 3, j, 1);

    int fd
        = open ("myBigChars/bin/15.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 15: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_16 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "+"
    for (int i = 2; i < 6; i++)
        bc_setbigcharpos (bigchars, i, 3, 1);
    for (int j = 1; j < 6; j++)
        bc_setbigcharpos (bigchars, 3, j, 1);

    int fd
        = open ("myBigChars/bin/16.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 16: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

void
index_17 ()
{
    int bigchars[2] = { 0 };

    // Формируем символ "-" (минус)
    for (int j = 1; j < 6; j++)
    {
        bc_setbigcharpos (bigchars, 3, j,
                          1); // Горизонтальная линия в середине
    }

    int fd
        = open ("myBigChars/bin/17.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    // printf ("index 17: ");
    if (bc_bigcharwrite (fd, bigchars, 1) == 0)
    {
        // printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);
}

int
generete ()
{
    index_0 ();
    index_1 ();
    index_2 ();
    index_3 ();
    index_4 ();
    index_5 ();
    index_6 ();
    index_7 ();
    index_8 ();
    index_9 ();
    index_10 ();
    index_11 ();
    index_12 ();
    index_13 ();
    index_14 ();
    index_15 ();
    index_16 ();
    index_17 ();
    // check();
    return 0;
}
