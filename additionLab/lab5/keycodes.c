#include <stdio.h>

int
main ()
{
    int c = getchar ();
    printf ("DEC: %d\nHEX: %x\nOCT: %o\n", c, c, c);
    return 0;
}
