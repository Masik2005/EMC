#include "../include/mySimpleComputer.h"
extern unsigned char fontData[18 * 8];
#define BLOCK_CHAR "\u2588"
#define HISTORY_SIZE 7

int trigger = 0;

typedef struct
{
  int address;
  int input;
  char valStr[16];
  int valid;
} termEvent;

void
printCell (int address, enum colors fg, enum colors bg)
{
  if (address < 0 || address >= N)
    {
      fprintf (stderr, "Error: Invalid address: %d\n", address);
      sc_regSet(FLAG_MEMORY, 1);
      return;
    } else sc_regSet(FLAG_MEMORY, 0);

  int row = address / 10 + 2;
  int col = (address % 10) * 6 + 5;

  mt_gotoXY (row, col);
  mt_setfgcolor (fg);
  mt_setbgcolor (bg);
  int value = RAM[address];
  int sign, command, operand;
  if (sc_commandDecode (value, &sign, &command, &operand) == -1)
    {
      sc_regSet (FLAG_ERROR, 1);
      trigger = 1;
    }
  else if (trigger == 0)
    {
      sc_regSet (FLAG_ERROR, 0);
    }
  char sign_char = (sign) ? '-' : '+';

  printf ("%c%02X%02X", sign_char, command, operand);

  mt_setdefaultcolor ();
}

void
printFlags (void)
{
  bc_box (1, 88, 3, 23, WHITE, BLACK, "Регистр флагов", RED, BLACK);

  mt_gotoXY (2, 95);
  printf ("%c ", (flags & FLAG_ZERO) ? '0' : '_');
  printf ("%c ", (flags & FLAG_OVERFLOW) ? 'P' : '_');
  printf ("%c ", (flags & FLAG_MEMORY) ? 'M' : '_');
  printf ("%c ", (flags & FLAG_IGNORE) ? 'T' : '_');
  printf ("%c", (flags & FLAG_ERROR) ? 'E' : '_');
}

void
printDecodedCommand (int value)
{
  bc_box (16, 4, 3, 61, WHITE, BLACK, "Редактируемая ячейка (формат)", RED,
          WHITE);

  mt_gotoXY (17, 5);
  uint16_t binary = (value & 0x7FFF);
  char bin[17];
  for (int i = 14; i >= 0; i--)
    {
      bin[14 - i] = (binary & (1 << i)) ? '1' : '0';
    }
  bin[15] = '\0';

  char hex[5];
  sprintf (hex, "%04X", binary);

  char oct[6];
  sprintf (oct, "%05o", binary);

  printf ("dec: %05d | oct: %s | hex: %s | bin: %s", value, oct, hex, bin);
}

void
printAccumulator (void)
{
  bc_box (1, 65, 3, 23, WHITE, BLACK, "Аккумулятор", RED, BLACK);
  mt_gotoXY (2, 67);
  char sign = (Accumulator < 0) ? '-' : '+';

  uint16_t binary = Accumulator & 0x7FFF;

  unsigned int high7 = (binary >> 7) & 0x7F;
  unsigned int low7 = binary & 0x7F;

  char hex[5];
  sprintf (hex, "%04X", binary);

  printf ("sc: %c%02X%02X hex: %s", sign, high7, low7, hex);
}

void
printCounters (void)
{
  bc_box (4, 65, 3, 23, WHITE, BLACK, "Счетчик команд", RED, BLACK);

  mt_gotoXY (5, 68);
  char sign = '+';
  int nothing = 0;
  printf ("T: %02d, IC: %c%04X", nothing, sign, CounterForComand);
}

void
printCommand (void)
{
  bc_box (4, 88, 3, 23, WHITE, BLACK, "Команда", RED, BLACK);
  mt_gotoXY (5, 94);

  int value = RAM[CounterForComand];
  int sign, command, operand;

  if (sc_commandDecode (value, &sign, &command, &operand) == -1)
    {
      printf ("! ");
    }

  char sign_char = (sign == 1) ? '-' : '+';

  printf ("%c %02X : %02X", sign_char, command, operand);
}

void
printTerm (int address, int input)
{
  static termEvent history[HISTORY_SIZE];
  static int count = 0;

  if (input == 1)
    {
      termEvent newEvent;
      newEvent.address = address;
      newEvent.input = input;
      newEvent.valid = 1;

      int value = RAM[address];
      char s = (value < 0) ? '-' : '+';
      unsigned int abs_value = (unsigned int)value & 0x7FFF;
      unsigned int high7 = (abs_value >> 7) & 0x7F;
      unsigned int low7 = abs_value & 0x7F;
      sprintf (newEvent.valStr, "%c%02X%02X", s, high7, low7);

      if (count < HISTORY_SIZE)
        {
          history[count++] = newEvent;
        }
      else
        {
          memmove (&history[0], &history[1],
                   (HISTORY_SIZE - 1) * sizeof (termEvent));
          history[HISTORY_SIZE - 1] = newEvent;
        }
    }
  else if (input == 2)
    {
      count = 0;
    }
  bc_box (19, 68, 9, 12, WHITE, BLACK, "IN/OUT", GREEN, WHITE);
  for (int i = 0; i < count; i++)
    {
      mt_gotoXY (20 + i, 69);
      printf ("%03d<-%s", history[i].address, history[i].valStr);
    }
}

void
printBigCell (void)
{
  bc_box (7, 65, 12, 46, WHITE, BLACK, "Редактируемая ячейка (увеличено)", RED,
          WHITE);

  int value;
  sc_memoryGet (EDITABLE_CELL, &value);

  char sign = (value < 0) ? '-' : '+';
  unsigned int abs_value = value & 0x7FFF;

  unsigned int high7 = (abs_value >> 7) & 0x7F;
  unsigned int low7 = abs_value & 0x7F;

  char str[6];

  char high_digits[3];
  char low_digits[3];
  snprintf (high_digits, sizeof (high_digits), "%02X", high7);
  snprintf (low_digits, sizeof (low_digits), "%02X", low7);

  snprintf (str, sizeof (str), "%c%s%s", sign, high_digits, low_digits);

  int charToIndex (char c)
  {
    c = toupper (c);
    if (c >= '0' && c <= '9')
      return c - '0';
    if (c >= 'A' && c <= 'F')
      return c - 'A' + 10;
    if (c == '+')
      return 16;
    if (c == '-')
      return 17;
    return 0;
  }

  int startRow = 9, startCol = 66;
  for (int i = 0; i < 5; i++)
    {
      if (i >= strlen (str))
        break;

      int index = charToIndex (str[i]);
      int big[2] = { 0 };

      for (int row = 0; row < 8; row++)
        {
          unsigned char glyph = fontData[index * 8 + row];
          for (int bit = 0; bit < 8; bit++)
            {
              int pixel = (glyph >> bit) & 1;
              bc_setbigcharpos (big, row, bit, pixel);
            }
        }

      bc_printbigchar (big, startRow, startCol + i * 9, WHITE, BLACK);
    }

  mt_gotoXY (17, 67);
  mt_setfgcolor (BLUE);
  printf ("Номер редактируемой ячейки: %d", EDITABLE_CELL);
  mt_setdefaultcolor ();
}

void
printInfo (void)
{
  bc_box (19, 80, 9, 31, WHITE, BLACK, "Клавиши", GREEN, WHITE);
  mt_gotoXY (20, 81);
  printf ("l - load  s - save  i - reset");
  mt_gotoXY (21, 81);
  printf ("r - run  t - step");
  mt_gotoXY (22, 81);
  printf ("ESC - quit");
  mt_gotoXY (23, 81);
  printf ("F5 - accumulator");
  mt_gotoXY (24, 81);
  printf ("F6 - instruction counter");
  mt_setdefaultcolor ();
  printf ("\033(B");
}