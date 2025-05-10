#include "../include/myBigChars.h"
#define CORNER "\033(0l\033(B"  // Верхний левый угол
#define HORIZ "\033(0q\033(B"   // Горизонтальная линия
#define VERT "\033(0x\033(B"    // Вертикальная линия
#define CORNER2 "\033(0k\033(B" // Верхний правый угол
#define CORNER3 "\033(0m\033(B" // Нижний левый угол
#define CORNER4 "\033(0j\033(B" // Нижний правый угол
#define BLOCK "\033(0a\033(B" // Закрашенный прямоугольник
int
bc_strlen (const char *str)
{
  if (!str)
    return 0;

  int count = 0;
  while (*str)
    {
      unsigned char c = *str;
      if ((c & 0x80) == 0)
        {
          str += 1;
        }
      else if ((c & 0xE0) == 0xC0)
        {
          str += 2;
        }
      else if ((c & 0xF0) == 0xE0)
        {
          str += 3;
        }
      else if ((c & 0xF8) == 0xF0)
        {
          str += 4;
        }
      else
        {
          return 0;
        }
      count++;
    }
  return count;
}

int
bc_printA (const char *str)
{
  if (!str)
    return -1;
  printf ("\033(0%s\033(B", str);
  return 0;
}

int
bc_box (int x1, int y1, int x2, int y2, enum colors box_fg, enum colors box_bg,
        const char *header, enum colors header_fg, enum colors header_bg)
{
  if (x2 < 2 || y2 < 2)
    return -1;

  mt_setfgcolor (box_fg);
  mt_setbgcolor (box_bg);

  mt_gotoXY (x1, y1);
  printf (CORNER);
  for (int i = 0; i < y2 - 2; i++)
    printf (HORIZ);
  printf (CORNER2);

  for (int i = 1; i < x2 - 1; i++)
    {
      mt_gotoXY (x1 + i, y1);
      printf (VERT);
      mt_gotoXY (x1 + i, y1 + y2 - 1);
      printf (VERT);
    }

  mt_gotoXY (x1 + x2 - 1, y1);
  printf (CORNER3);
  for (int i = 0; i < y2 - 2; i++)
    printf (HORIZ);
  printf (CORNER4);

  if (header)
    {
      int len = bc_strlen (header);
      if (len > 0 && len < y2 - 2)
        {
          mt_gotoXY (x1, y1 + (y2 - len) / 2);
          mt_setfgcolor (header_fg);
          mt_setbgcolor (header_bg);
          printf ("%s", header);
        }
    }

  mt_setdefaultcolor ();
  return 0;
}

int
bc_setbigcharpos (int *big, int x, int y, int value)
{
  if (!big || x < 0 || x > 7 || y < 0 || y > 7)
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
  if (!big || !value || x < 0 || x > 7 || y < 0 || y > 7)
    return -1;

  *value = (big[x / 4] >> (y + (x % 4) * 8)) & 1;
  return 0;
}

int
bc_printbigchar (int big[2], int x, int y, enum colors fg, enum colors bg)
{
  mt_setfgcolor (fg);
  mt_setbgcolor (bg);

  printf ("\033(0");

  for (int i = 0; i < 8; i++)
    {
      mt_gotoXY (x + i, y);
      int num = (i < 4) ? big[0] : big[1];
      int line = (i < 4) ? i : i - 4;

      unsigned char bits = (num >> (line * 8)) & 0xFF;

      for (int j = 0; j < 8; j++)
        {
          if (bits & (0x80 >> j))
            {
              printf ("a");
            }
          else
            {
              printf (" ");
            }
        }
    }

  printf ("\033(B");

  mt_setdefaultcolor ();
  return 0;
}

int
bc_bigcharwrite (int fd, int *big, int count)
{
  if (fd < 0 || !big || count < 1)
    return -1;

  ssize_t size = sizeof (int) * 2 * count;
  if (write (fd, big, size) != size)
    return -1;

  return 0;
}

int
bc_bigcharread (int fd, int *big, int need_count, int *count)
{
  if (fd < 0 || !big || !count || need_count < 1)
    return -1;

  ssize_t size = sizeof (int) * 2 * need_count;
  ssize_t read_size = read (fd, big, size);

  if (read_size < 0)
    return -1;

  *count = read_size / (sizeof (int) * 2);
  return 0;
}
