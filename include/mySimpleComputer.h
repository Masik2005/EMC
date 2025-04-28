#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef MYSIMPLECOMPUTER_H
#define MYSIMPLECOMPUTER_H

// блок 1

void printRAM ();

int sc_memoryInit (void); // всё зануляет

int sc_memorySet (int address, int value); // RAM[address] = value

int sc_memoryGet (int address, int *value); // value = RAM[address]

int sc_memorySave (char *filename); // запись в бинарник

int sc_memoryLoad (char *filename); // читает из бинарника

// блок 2

int sc_regInit (void); // инициализирует регистр флагов нулями по-умолчанию

int sc_regSet (int registers,
               int value); // устанавливает значение для регистров флагов по
                           // маскам в макросах

int sc_regGet (int registers,
               int *value); // возвращает значение указанного флага

int sc_accumulatorInit (void); // инициализирует массив аккумуляторов

int sc_accumulatorSet (int value); // устанавливает значение аккумулятора

int sc_accumulatorGet (int *value); // возвращает значение аккумулятора

int sc_icounterInit (void); // инициализирует счетчик команд

int sc_icounterSet (int value); // устанавливает значение счетчика команд

int sc_icounterGet (int *value); // возвращает значение счетчика команд

// блок 3

int
sc_commandValidate (int command); // Проверяет корректность значения команды.

int sc_commandEncode (
    int sign, int command, int operand,
    int *value); // Проверяет значения знака, команды и операнда на
                 // допустимость. Возвращает статус выполнения. Кодирует
                 // значения в одно целое число по заданному формату.

int sc_commandDecode (
    int value, int *sign, int *command,
    int *operand); // Извлекает знак, команду и операнд из закодированного
                   // значения. Проверяет корректность декодированных значений.
                   // Возвращает статус выполнения.

// блок 4

void printCell (int address); // выводит на экран содержимое ячейки оперативной
                              // памяти по указанному адресу

void printFlags (void); // выводит значения флагов

void printDecodedCommand (
    int value); // выводит переданное значение в разных системах счисления

void printAccumulator (void); // выводит значение аккумулятора

void printCounters (void); // выводит значение счетчика команд

#endif
