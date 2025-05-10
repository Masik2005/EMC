#include "../include/myBigChars.h"
#include "../include/myReadKey.h"
#include "../include/mySimpleComputer.h"
#include "../include/myTerm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define FONT_FILE_DEFAULT "console/font.bin"
#define FONT_SIZE (18 * 8)
#define MEMORY_SIZE 128
#define CELLS_PER_ROW 10
extern int trigger;
unsigned char fontData[FONT_SIZE];
int EDITABLE_CELL = 0;
int sign, command, operand;
int
loadFont (const char *filename)
{
  FILE *file = fopen (filename, "rb");
  if (!file)
    {
      fprintf (stderr, "Error: Cannot open font file \"%s\".\n", filename);
      return -1;
    }

  size_t bytesRead = fread (fontData, 1, FONT_SIZE, file);
  fclose (file);

  if (bytesRead != FONT_SIZE)
    {
      fprintf (stderr, "Error: Invalid font file \"%s\" (wrong size).\n",
               filename);
      return -1;
    }

  return 0;
}


void checkCommandAtCell(int address) {
    if (sc_commandDecode(RAM[address], &sign, &command, &operand) == -1) {
        sc_regSet(FLAG_ERROR, 1);
        trigger = 1;
    }
    else {
        sc_regSet(FLAG_ERROR, 0);
        trigger = 0;
    }
}

void
updateDisplay ()
{
  mt_clrscr ();
  mt_setcursorvisible (0);

  bc_box (1, 4, 15, 61, WHITE, BLACK, "Оперативная память", RED, BLACK);

  for (int address = 0; address < MEMORY_SIZE; address++)
    {
      if (address == EDITABLE_CELL)
        {
          printCell (address, BLACK, WHITE);
        }
      else
        {
          printCell (address, WHITE, BLACK);
        }
    }
  fflush (stdout);
  printDecodedCommand (RAM[EDITABLE_CELL]);
  fflush (stdout);
  printAccumulator ();
  fflush (stdout);
  printCounters ();
  fflush (stdout);
  printCommand ();
  fflush(stdout); checkCommandAtCell(EDITABLE_CELL);
  printFlags ();
  fflush (stdout);
  printInfo ();
  fflush (stdout);
  printBigCell ();
  fflush (stdout);

  printTerm (EDITABLE_CELL, 0);
  fflush (stdout);
}


int
main (int argc, char *argv[])
{
  if (!isatty (STDOUT_FILENO))
    {
      fprintf (stderr, "Error: Output stream is not a terminal.\n");
      return 1;
    }

  int rows, cols;
  if (mt_getscreensize (&rows, &cols) == -1)
    {
      fprintf (stderr, "Error: Cannot get screen size.\n");
      return 1;
    }
  if (rows < MIN_SCREEN_ROWS || cols < MIN_SCREEN_COLS)
    {
      fprintf (stderr,
               "Error: Screen is too small (%dx%d). Need at least %dx%d.\n",
               rows, cols, MIN_SCREEN_ROWS, MIN_SCREEN_COLS);
      return 1;
    }

  const char *fontFile = (argc > 1) ? argv[1] : FONT_FILE_DEFAULT;
  if (loadFont (fontFile) == -1)
    {
      return 1;
    }

  sc_memoryInit ();
  sc_regInit ();
  sc_accumulatorInit ();
  sc_icounterInit ();
  sc_regSet (FLAG_IGNORE, 1);
  sc_accumulatorSet (16383);
  sc_icounterSet (15);

  sc_memorySet (0, -6708);
  sc_memorySet (10, 6708);
  sc_memorySet (1, -16384);
  sc_memorySet (2, 16383);
  sc_memorySet (15, 9999);

  if (rk_mytermsave () == -1 || rk_mytermregime (1, 0, 0, 0, 0) == -1)
    {
      fprintf (stderr, "Error: Cannot setup terminal.\n");
      return 1;
    }

  key_t key;
  int running = 1;
  mt_clrscr ();
  mt_setcursorvisible (0);
  updateDisplay ();

  while (running)
    {
      checkCommandAtCell(EDITABLE_CELL);
      if (rk_readkey (&key) == -1)
        {
          fprintf (stderr, "Error: Cannot read key.\n");
          break;
        }
      switch (key)
        {
        case KEY_ESC:
          running = 0;
          break;
        case KEY_ENTER:
          {
            char input[64] = { 0 };
            int pos = 0;
            int new_value;
            key_t k;
            int row = (EDITABLE_CELL / CELLS_PER_ROW) + 2;
            int col = (EDITABLE_CELL % CELLS_PER_ROW) * 6 + 5;

            mt_gotoXY (row, col);

            printf ("       ");
            fflush (stdout);

            mt_gotoXY (row, col);

            rk_mytermregime (1, 0, 1, 0, 1);
            mt_setcursorvisible (1);

            while (1)
              {
                if (rk_readkey (&k) == -1)
                  break;
                if (k == KEY_ENTER)
                  break;
                else if (k == KEY_BACKSPACE)
                  {
                    if (pos > 0)
                      {
                        pos--;
                        input[pos] = '\0';
                        printf ("\b \b");
                        fflush (stdout);
                      }
                  }
                else if ((k >= KEY_0 && k <= KEY_9) || k == KEY_PLUS
                         || k == KEY_MINUS)
                  {
                    char ch = '\0';
                    if (k >= KEY_0 && k <= KEY_9)
                      {
                        ch = '0' + (k - KEY_0);
                      }
                    else if (k == KEY_PLUS)
                      {
                        ch = '+';
                      }
                    else if (k == KEY_MINUS)
                      {
                        ch = '-';
                      }
                    if (pos < (int)(sizeof (input) - 1))
                      {
                        input[pos++] = ch;
                        input[pos] = '\0';
                        printf ("%c", ch);
                        fflush (stdout);
                      }
                  }
              }
            mt_setcursorvisible (0);
            rk_mytermregime (1, 0, 0, 0, 0);
            if (pos > 0)
              {
                new_value = atoi (input);
                if (new_value > MAX_VALUE || new_value < MIN_VALUE)
                  {
                    mt_gotoXY (24, 1);
                    printf ("Value out of range!");
                  }
                else
                  {
                    RAM[EDITABLE_CELL] = new_value;
                    trigger = 0;
                    printTerm (EDITABLE_CELL, 1);
                  }
              }
            updateDisplay ();
            break;
          }
        case KEY_F5:
          {
            char input[64] = { 0 };
            int pos = 0;
            int new_value;
            key_t k;
            int accRow = 2, accCol = 67;

            mt_gotoXY (accRow, accCol);
            printf ("       ");
            fflush (stdout);
            mt_gotoXY (accRow, accCol);

            rk_mytermregime (1, 0, 1, 0, 1);
            mt_setcursorvisible (1);

            while (1)
              {
                if (rk_readkey (&k) == -1)
                  break;
                if (k == KEY_ENTER)
                  break;
                else if (k == KEY_BACKSPACE)
                  {
                    if (pos > 0)
                      {
                        pos--;
                        input[pos] = '\0';
                        printf ("\b \b");
                        fflush (stdout);
                      }
                  }
                else if ((k >= KEY_0 && k <= KEY_9) || k == KEY_PLUS
                         || k == KEY_MINUS)
                  {
                    char ch = '\0';
                    if (k >= KEY_0 && k <= KEY_9)
                      ch = '0' + (k - KEY_0);
                    else if (k == KEY_PLUS)
                      ch = '+';
                    else if (k == KEY_MINUS)
                      ch = '-';

                    if (pos < (int)(sizeof (input) - 1))
                      {
                        input[pos++] = ch;
                        input[pos] = '\0';
                        printf ("%c", ch);
                        fflush (stdout);
                      }
                  }
              }
            mt_setcursorvisible (0);
            rk_mytermregime (1, 0, 0, 0, 0);

            if (pos > 0)
              {
                new_value = atoi (input);
                if (new_value > MAX_VALUE || new_value < MIN_VALUE)
                  {
                    mt_gotoXY (24, 1);
                    printf ("Value out of range!");
                  }
                else
                  {
                    sc_accumulatorSet (new_value);
                  }
              }
            updateDisplay ();
            break;
          }
        case KEY_F6:
          {
            char input[64] = { 0 };
            int pos = 0;
            int new_value;
            key_t k;
            int cntRow = 5, cntCol = 68;

            mt_gotoXY (cntRow, cntCol);
            printf ("       ");
            fflush (stdout);
            mt_gotoXY (cntRow, cntCol);

            rk_mytermregime (1, 0, 1, 0, 1);
            mt_setcursorvisible (1);

            while (1)
              {
                if (rk_readkey (&k) == -1)
                  break;
                if (k == KEY_ENTER)
                  break;
                else if (k == KEY_BACKSPACE)
                  {
                    if (pos > 0)
                      {
                        pos--;
                        input[pos] = '\0';
                        printf ("\b \b");
                        fflush (stdout);
                      }
                  }
                else if ((k >= KEY_0 && k <= KEY_9) || k == KEY_PLUS
                         || k == KEY_MINUS)
                  {
                    char ch = '\0';
                    if (k >= KEY_0 && k <= KEY_9)
                      ch = '0' + (k - KEY_0);
                    else if (k == KEY_PLUS)
                      ch = '+';
                    else if (k == KEY_MINUS)
                      ch = '-';

                    if (pos < (int)(sizeof (input) - 1))
                      {
                        input[pos++] = ch;
                        input[pos] = '\0';
                        printf ("%c", ch);
                        fflush (stdout);
                      }
                  }
              }
            mt_setcursorvisible (0);
            rk_mytermregime (1, 0, 0, 0, 0);

            if (pos > 0)
              {
                new_value = atoi (input);
                if (new_value > MAX_VALUE || new_value < MIN_VALUE)
                  {
                    mt_gotoXY (24, 1);
                    printf ("Value out of range!");
                  }
                else
                  {
                    sc_icounterSet (new_value);
                  }
              }
            updateDisplay ();
            break;
          }
        case KEY_L:
          {
            char filename[128];
            rk_mytermrestore ();
            mt_setcursorvisible (1);
            mt_gotoXY (24, 1);
            printf ("Load filename: ");
            fflush (stdout);
            scanf ("%127s", filename);
            rk_mytermregime (1, 0, 0, 0, 0);
            mt_setcursorvisible (0);

            sc_memoryLoad (filename);
            updateDisplay ();
            break;
          }

        case KEY_S:
          {
            char filename[128];
            rk_mytermrestore ();
            mt_setcursorvisible (1);
            mt_gotoXY (24, 1);
            printf ("Save filename: ");
            fflush (stdout);
            scanf ("%127s", filename);
            rk_mytermregime (1, 0, 0, 0, 0);
            mt_setcursorvisible (0);

            sc_memorySave (filename);
            updateDisplay ();
            break;
          }

        case KEY_I:
          {
            sc_memoryInit ();
            sc_regInit ();
            sc_accumulatorInit ();
            sc_icounterInit ();
            printTerm (EDITABLE_CELL, 2);
            updateDisplay ();
            break;
          }
        case KEY_UP:
          if (EDITABLE_CELL < CELLS_PER_ROW)
            {
              int column = EDITABLE_CELL % CELLS_PER_ROW;
              EDITABLE_CELL = MEMORY_SIZE - CELLS_PER_ROW + column + 2;
            }
          else
            {
              EDITABLE_CELL -= CELLS_PER_ROW;
          }checkCommandAtCell(EDITABLE_CELL);
          updateDisplay ();
          break;
        case KEY_DOWN:
          if (EDITABLE_CELL >= MEMORY_SIZE - CELLS_PER_ROW)
            {
              int column = EDITABLE_CELL % CELLS_PER_ROW;
              EDITABLE_CELL = column;
            }
          else
            {
              EDITABLE_CELL += CELLS_PER_ROW;
            }checkCommandAtCell(EDITABLE_CELL);
          updateDisplay ();
          break;

        case KEY_LEFT:
          if (EDITABLE_CELL % CELLS_PER_ROW == 0)
            {
              EDITABLE_CELL += CELLS_PER_ROW - 1;
              if (EDITABLE_CELL >= MEMORY_SIZE)
                {
                  EDITABLE_CELL = MEMORY_SIZE - 1;
                }
            }
          else
            {
              EDITABLE_CELL--;
            }checkCommandAtCell(EDITABLE_CELL);
          updateDisplay ();
          break;

        case KEY_RIGHT:
          if ((EDITABLE_CELL + 1) % CELLS_PER_ROW == 0)
            {
              EDITABLE_CELL -= CELLS_PER_ROW - 1;
            }
          else
            {
              EDITABLE_CELL++;
            }
          if (EDITABLE_CELL >= MEMORY_SIZE)
            {
              EDITABLE_CELL = 0;
            }checkCommandAtCell(EDITABLE_CELL);
          updateDisplay ();
          break;
        default:
          break;
        }
    }

  rk_mytermrestore ();
  mt_setcursorvisible (1);
  mt_gotoXY (rows, 1);

  return 0;
}