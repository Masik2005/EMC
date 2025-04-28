#include "../../include/myBigChars.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void
check (char filename[50])
{
    int bigchars[2] = { 0 };
    int count;

    int fd = open (filename, O_RDONLY);
    if (fd < 0)
    {
        // perror ("Error opening file");
        return;
    }

    if (bc_bigcharread (fd, bigchars, 1, &count) == 0)
    {
        printf ("SUCCESS\n");
    }
    else
    {
        printf ("ERROR\n");
    }

    close (fd);

    bc_printbigchar (bigchars, 10, 5, WHITE, BLACK);
}

int
main (int argc, char *argv[])
{
    if (argc < 2)
    {
        printf ("Usage: %s <file_number>\n", argv[0]);
        return 1;
    }

    int number = atoi (argv[1]);
    char filename[50];
    snprintf (filename, sizeof (filename), "myBigChars/bin/%d.dat", number);

    check (filename);

    return 0;
}
