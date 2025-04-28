#ifndef MYRETM_H
#define MYRETM_H

#include "../display/src/color.h"
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

int mt_clrscr (void); // очищает терминал

int mt_gotoXY (int x, int y); // перемещает курсур в позицию x,y

int mt_getscreensize (int *y, int *x); // определяет размер терминала

int
mt_setfgcolor (enum colors color); // красит выводимый текст в переданный цвет

int mt_setbgcolor (enum colors color); // красит фон в переданный цвет

int mt_setdefaultcolor (void); // устанавливает все значения по дефолту

int mt_setcursorvisible (
    int value); // скрывает или показывает курсор. 0 - курсор скрыт

int mt_delline (void); // НЕ РАБОТАЕТ!!!!!!!!!
// а вообще очищает текущую строку

// блок 2

void printCellMyTerm (int address, enum colors fg,
                      enum colors bg); // функция выводит значение ячейки
// памяти с учетом заданных цветов символов и фона
void printFlagsMyTerm (void); // выводит значения флагов в нужном месте экрана
void
printDecodedCommandMyTerm (int value); // выводит значения в нужно месте экрана
void printAccumulatorMyTerm (void); // выводит значения в нужно месте экрана
void printCountersMyTerm (
    void); // выводит значения счетчика команд в нужно месте экрана
void printTerm (int address,
                int input); // выводит очередную строку в блок “IN—OUT”
void printCommand (
    void); // выводит результат декодирования ячейки памяти, адрес которой
// указан в счетчике команд

#endif
