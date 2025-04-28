#include "../../include/myBigChars.h"

int
bc_strlen (char *str)
{
    if (!str)
        return 0;
    size_t len = 0;
    while (*str)
    {
        if ((*str & 0xC0) != 0x80)
            len++; // тест на то, что символ utf-8
        str++;
    }
    return len;
}

int
bc_printA (char *str)
{
    if (!str)
        return -1;
    system ("tput smacs");
    printf ("%s", str);
    system ("tput rmacs");
    return 0;
}

int
bc_box (int x1 __attribute__ ((unused)), int y1 __attribute__ ((unused)),
        int x2, int y2, enum colors box_fg, enum colors box_bg,
        char *header __attribute__ ((unused)),
        enum colors header_fg __attribute__ ((unused)),
        enum colors header_bg __attribute__ ((unused)))
{
    if (x2 <= 0 || y2 <= 0)
        return -1;
    printf ("\033[%dm\033[%dm", 30 + box_fg, 40 + box_bg);
    for (int i = 0; i < x2; i++)
    {
        for (int j = 0; j < y2; j++)
        {
            if (i == 0 || i == x2 - 1 || j == 0 || j == y2 - 1)
                printf ("#");
            else
                printf (" ");
        }
        printf ("\n");
    }
    printf ("\033[0m");
    return 0;
}

int
bc_setbigcharpos (int *big, int x, int y, int value)
{
    if (x < 0 || x > 7 || y < 0 || y > 7)
        return -1;
    if (value)
        big[x / 4] |= (1 << (y + (x % 4) * 8));
    else
        big[x / 4] &= ~(1 << (y + (x % 4) * 8));
    return 0;
}

int
bc_getbigcharpos (int *big, int x, int y, int *value)
{
    if (x < 0 || x > 7 || y < 0 || y > 7 || !value)
        return -1;
    *value = (big[x / 4] >> (y + (x % 4) * 8)) & 1;
    return 0;
}

int
bc_getbigcharpos2 (int *big, int x, int y, int *value)
{
    if (x < 0 || x >= 8 || y < 0 || y >= 8 || !big || !value)
    {
        return -1;
    }

    int index = x * 8 + y;
    int mask = 1 << (index % 32);

    if (index < 32)
    {
        *value = (big[0] & mask) ? 1 : 0;
    }
    else
    {
        *value = (big[1] & mask) ? 1 : 0;
    }

    return 0;
}

int
bc_printbigchar (int big[2], int x, int y, enum colors fg, enum colors bg)
{
    printf ("\033[%dm\033[%dm", 30 + fg, 40 + bg);
    for (int i = 0; i < 8; i++)
    {
        printf ("\033[%d;%dH", y + i, x);
        for (int j = 0; j < 8; j++)
        {
            int value;
            bc_getbigcharpos (big, i, j, &value);
            printf ("%s", value ? "█" : " ");
        }
    }
    printf ("\033[0m\n");
    return 0;
}

int
bc_bigcharwrite (int fd, int *big, int count)
{
    if (fd < 0 || !big || count <= 0)
        return -1;
    ssize_t written = write (fd, big, count * sizeof (int) * 2);
    return written == (ssize_t)(count * sizeof (int) * 2) ? 0 : -1;
}

int
bc_bigcharread (int fd, int *big, int need_count, int *count)
{
    if (fd < 0 || !big || !count || need_count <= 0)
        return -1;
    int bytesRead = read (fd, big, need_count * sizeof (int) * 2);
    if (bytesRead < 0)
        return -1;
    *count = bytesRead / (sizeof (int) * 2);
    return 0;
}
