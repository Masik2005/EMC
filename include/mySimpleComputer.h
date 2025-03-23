#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef MYSIMPLECOMPUTER_H
#define MYSIMPLECOMPUTER_H

#define N 128

#define FLAG_ZERO 0x01 // флаг нуля (ошибка деления на 0)
#define FLAG_OVERFLOW 0x02 // флаг переполнения
#define FLAG_MEMORY 0x04 // флаг ошибки выхода за границы памяти
#define FLAG_IGNORE 0x08 // флаг игнорирования тактовых импульсов
#define FLAG_ERROR 0x10 // флаг получения неверной команды
#define REG_COUNT 5 // количество флагов, которое используем
#define INVALID_REGISTR -1

#define COMMAND_BITS 4
#define OPERAND_BITS 8
#define SIGN_BITS 1

#define MAX_COMMAND (1 << COMMAND_BITS) - 1 // 15
#define MAX_OPERAND (1 << OPERAND_BITS) - 1 // 255
extern int flags;                           // Регистр флагов
extern int Accumulator;                     // Аккумулятор
extern int CounterForComand;                // Счетчик команд
extern int RAM[N];

// блок озу
void printRAM ();

int sc_memoryInit (void); // всё зануляет

int sc_memorySet (int address, int value); // RAM[address] = value

int sc_memoryGet (int address, int *value); // value = RAM[address]

int sc_memorySave (char *filename); // запись в бинарник

int sc_memoryLoad (char *filename); // читает из бинарника

// блок регистров

int sc_regInit (void); // инициализирует регистр флагов нулями по-умолчанию

int sc_regSet (int registers,
               int value); // устанавливает значение для регистров
                           // флагов по маскам в макросах

int sc_regGet (int registers,
               int *value); // возвращает значение указанного флага

int sc_accumulatorInit (void); // инициализирует массив аккумуляторов

int sc_accumulatorSet (int value); // устанавливает значение аккумулятора

int sc_accumulatorGet (int *value); // возвращает значение аккумулятора

int sc_icounterInit (void); // инициализирует счетчик команд

int sc_icounterSet (int value); // устанавливает значение счетчика команд

int sc_icounterGet (int *value); // возвращает значение счетчика команд

// блок устройства управления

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

// блок ввода-вывода

void printCell (int address); // выводит на экран содержимое ячейки оперативной
                              // // памяти по указанному адресу

void printFlags (void); // выводит значения флагов

void printDecodedCommand (
    int value); // выводит переданное значение в разных системах счисления

void printAccumulator (void); // выводит значение аккумулятора

void printCounters (void); // выводит значение счетчика команд

#endif
