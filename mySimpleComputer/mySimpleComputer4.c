#include "../include/mySimpleComputer.h"

char bin[16];

char *
binaryToHex (const char *binary)
{
  if (binary == NULL || *binary == '\0')
    {
      return NULL;
    }

  while (*binary == '0')
    {
      binary++;
    }

  if (*binary == '\0')
    {
      char *result = malloc (2);
      strcpy (result, "0");
      return result;
    }

  int binLen = strlen (binary);

  int paddedLength = (binLen % 4 == 0) ? binLen : binLen + (4 - binLen % 4);
  char *paddedBinary = malloc (paddedLength + 1);

  int zerosToAdd = paddedLength - binLen;
  memset (paddedBinary, '0', zerosToAdd);
  strcpy (paddedBinary + zerosToAdd, binary);

  int hexLen = paddedLength / 4;
  char *hex = malloc (hexLen + 1);
  hex[hexLen] = '\0';

  const char *hexTable = "0123456789ABCDEF";

  for (int i = 0; i < hexLen; i++)
    {
      int value = 0;
      for (int j = 0; j < 4; j++)
        {
          value = (value << 1) | (paddedBinary[i * 4 + j] - '0');
        }
      hex[i] = hexTable[value];
    }

  free (paddedBinary);
  return hex;
}

char *
decimalToBinary (int num)
{
  char *binary = (char *)malloc (17 * sizeof (char));
  if (!binary)
    return NULL;

  unsigned int unum = (num < 0) ? -num : num;

  for (int i = 14; i >= 1; i--)
    {
      binary[i] = (unum % 2) ? '1' : '0';
      unum /= 2;
    }

  binary[0] = (num < 0) ? '1' : '0';

  if (num < 0)
    {
      for (int i = 1; i < 15; i++)
        {
          binary[i] = (binary[i] == '0') ? '1' : '0';
        }

      int carry = 1;
      for (int i = 14; i >= 1; i--)
        {
          if (carry == 0)
            break;
          if (binary[i] == '0')
            {
              binary[i] = '1';
              carry = 0;
            }
          else
            {
              binary[i] = '0';
            }
        }
    }

  binary[15] = '\0';
  return binary;
}

void
bin_to_hex (const char mas[7], char out[3])
{
  int decimal = 0;

  for (int i = 0; i < 7; i++)
    {
      if (mas[i] == '1')
        {
          decimal = (decimal << 1) | 1;
        }
      else if (mas[i] == '0')
        {
          decimal = (decimal << 1);
        }
      else
        {
          out[0] = out[1] = '?';
          out[2] = '\0';
          return;
        }
    }

  snprintf (out, 3, "%02X", decimal);
}

void
printCell (int address, enum colors fg, enum colors bg)
{
  if (address < 0 || address >= N)
    {
      fprintf (stderr, "Error: Invalid address: %d\n", address);
      return;
    }

  int row = address / 10 + 2;
  int col = (address % 10) * 6 + 5;

  mt_gotoXY (row, col);
  mt_setfgcolor (fg);
  mt_setbgcolor (bg);

  char *bin = decimalToBinary (RAM[address]);
  char output[6], hex1[3], hex2[3];
  ;
  output[0] = (RAM[address] < 0) ? '-' : '+';

  char a[7], b[7];
  for (int j = 0; j < 7; j++)
    {
      a[j] = bin[j + 1];
      b[j] = bin[j + 8];
    }

  bin_to_hex (a, hex1);
  bin_to_hex (b, hex2);

  output[1] = hex1[0];
  output[2] = hex1[1];
  output[3] = hex2[0];
  output[4] = hex2[1];
  output[5] = '\0';

  printf ("%s", output);

  mt_setdefaultcolor ();
}

void
printFlags (int value)
{
  if (value == 0)
    {
      flags |= FLAG_ZERO;
    }
  else
    {
      flags &= ~FLAG_ZERO;
    }

  if (value < 0)
    {
      flags |= FLAG_OVERFLOW;
    }
  else
    {
      flags &= ~FLAG_OVERFLOW;
    }

  if (value < MIN_VALUE || value > MAX_VALUE)
    {
      flags |= FLAG_MEMORY; // Установить флаг MEMORY (ошибка памяти)
    }
  else
    {
      flags &= ~FLAG_MEMORY; // Сбросить флаг MEMORY
    }

  mt_gotoXY (2, 90);
  mt_setfgcolor (RED);
  printf ("Флаги: ");
  mt_setdefaultcolor ();
  mt_gotoXY (3, 90);
  printf ("%c ", (flags & FLAG_ZERO) ? '0' : '_');     // ZERO
  printf ("%c ", (flags & FLAG_OVERFLOW) ? 'P' : '_'); // OVERFLOW
  printf ("%c ", (flags & FLAG_MEMORY) ? 'M' : '_');   // MEMORY
  printf ("%c ", (flags & FLAG_IGNORE) ? 'T' : '_');   // IGNORE
  printf ("%c\n", (flags & FLAG_ERROR) ? 'E' : '_');   // ERROR
}

void
printDecodedCommand (int value)
{
  mt_gotoXY (15, 5);
  mt_setfgcolor (RED);
  printf ("Decoded Command: ");
  mt_setdefaultcolor ();
  mt_gotoXY (16, 5);

  uint16_t binary = (value & 0x7FFF);
  for (int i = 14; i >= 0; i--)
    {
      bin[14 - i] = (binary & (1 << i)) ? '1' : '0';
    }
  bin[15] = '\0';

  char hex[5];
  sprintf (hex, "%04X", binary);

  char oct[6];
  sprintf (oct, "%05o", binary);

  printf ("dec: %05d | oct: %s | hex: %s | bin: %s\n", value, oct, hex, bin);
}

void
printAccumulator (void)
{
  mt_gotoXY (2, 70);
  mt_setfgcolor (RED);
  printf ("Accumulator: ");
  mt_setdefaultcolor ();
  mt_gotoXY (3, 70);
  char sign = '+';
  printf ("sc: %c%04X hex: %X", sign, Accumulator, Accumulator);
}

void
printCounters (void)
{
  mt_gotoXY (4, 70);
  mt_setfgcolor (RED);
  printf ("Command Counter: ");
  mt_setdefaultcolor ();
  mt_gotoXY (5, 70);
  char sign = '+';
  printf ("T: %02d, IC: %c%04X", CounterForComand, sign, CounterForComand);
}

void
printCommand (void)
{
  mt_gotoXY (4, 90);
  int value = RAM[CounterForComand];
  int sign, command, operand;
  sc_commandDecode (value, &sign, &command, &operand);

  mt_setfgcolor (RED);
  printf ("Command: ");
  mt_setdefaultcolor ();
  mt_gotoXY (5, 90);

  // Проверка на ошибку команды
  if (sc_commandValidate (command) == -1)
    {
      printf ("! ");
    }

  // Вывод знака
  printf ("%c ", (bin[0] == '1') ? '-' : '+');

  // Разбиваем bin на a и b
  char a[8] = { 0 }; // 7 бит + '\0' (дополним до 8)
  char b[8] = { 0 }; // 7 бит + '\0'

  // Копируем a (bin[1..7])
  for (int i = 0; i < 7; i++)
    {
      a[i] = bin[i + 1];
    }

  // Копируем b (bin[8..14])
  for (int i = 0; i < 7; i++)
    {
      b[i] = bin[i + 8];
    }

  char *hexA = binaryToHex (a);
  char *hexB = binaryToHex (b);

  printf ("%s : %s", hexA, hexB);

  free (hexA);
  free (hexB);
}

void
printTerm ()
{
  mt_gotoXY (17, 7);
  mt_setfgcolor (GREEN);
  printf ("IN/OUT: ");
  mt_setdefaultcolor ();

  int cells_to_display[] = { 0, 1, 2, 3, 4, 10, 15 };
  int num_cells = sizeof (cells_to_display) / sizeof (cells_to_display[0]);

  for (int i = 0; i < num_cells; i++)
    {
      int cell_index = cells_to_display[i];
      int value = RAM[cell_index];
      char sign = (value < 0) ? '-' : '+';
      value = (value < 0) ? -value : value;

      mt_setfgcolor (WHITE);
      mt_setbgcolor (BLACK);

      mt_gotoXY (18 + i, 5);
      printf ("%02d > %c%04X", cell_index, sign, value);
    }
  mt_setdefaultcolor ();
}