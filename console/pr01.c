#include "../include/mySimpleComputer.h"
#include "../include/myTerm.h"
#include <stdio.h>
#include <unistd.h>

int
main ()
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

  sc_memoryInit ();
  sc_regInit ();
  sc_accumulatorInit ();
  sc_icounterInit ();

  int value = 16383;
  sc_memorySet (EDITABLE_CELL, value);
  sc_memorySet (10, 1111);
  sc_memorySet (1, -16384);
  sc_memorySet (2, 16383);
  sc_memorySet (15, 9999);

  mt_clrscr ();
  mt_setcursorvisible (0);

  mt_setfgcolor (RED);
  printf ("RAM: ");
  mt_setdefaultcolor ();
  for (int address = 0; address < N; address++)
    {
      if (address == EDITABLE_CELL)
        printCell (address, BLACK, WHITE);
      else
        printCell (address, WHITE, BLACK);
    }

  // (B) Блок "Редактируемая ячейка": декодированное значение
  printDecodedCommand (RAM[EDITABLE_CELL]);

  // (C) Блок "Аккумулятор"
  printAccumulator ();

  // (D) Блок "Регистр флагов"
  printFlags (value);

  // (E) Блок "Счетчик команд"
  printCounters ();

  // (F) Блок "Команда"
  printCommand ();

  printTerm ();

  mt_setcursorvisible (1);
  mt_gotoXY (rows, 1);

  return 0;
}
