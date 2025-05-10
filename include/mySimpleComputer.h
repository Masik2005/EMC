#ifndef MYSIMPLECOMPUTER_H
#define MYSIMPLECOMPUTER_H

#include "myBigChars.h"
#include "myReadKey.h"
#include "myTerm.h"
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 128
#define MAX_VALUE 16383
#define MIN_VALUE -16384

#define FLAG_ZERO 0x01 // флаг нуля (ошибка деления на 0)
#define FLAG_OVERFLOW 0x02 // флаг переполнения
#define FLAG_MEMORY 0x04 // флаг ошибки выхода за границы памяти
#define FLAG_IGNORE 0x08 // флаг игнорирования тактовых импульсов
#define FLAG_ERROR 0x10 // флаг получения неверной команды
#define REG_COUNT 5
#define INVALID_REGISTR -1

#define COMMAND_BITS 7
#define OPERAND_BITS 7
#define SIGN_BITS 1

#define MAX_COMMAND 0x7F
#define MAX_OPERAND 0x7F
extern int flags;
extern int Accumulator;
extern int CounterForComand;
extern int RAM[N];
extern int EDITABLE_CELL;

void printRAM ();

int sc_memoryInit (void);

int sc_memorySet (int address, int value);

int sc_memoryGet (int address, int *value);

int sc_memorySave (char *filename);

int sc_memoryLoad (char *filename);

int sc_regInit (void);

int sc_regSet (int registers, int value);

int sc_regGet (int registers, int *value);

int sc_accumulatorInit (void);

int sc_accumulatorSet (int value);

int sc_accumulatorGet (int *value);

int sc_icounterInit (void);

int sc_icounterSet (int value);

int sc_icounterGet (int *value);

int sc_commandValidate (int command);

int sc_commandEncode (int sign, int command, int operand, int *value);

int sc_commandDecode (int value, int *sign, int *command, int *operand);

void printCell (int address, enum colors fg, enum colors bg);
void printFlags (void);
void printDecodedCommand (int value);
void printAccumulator (void);
void printCounters (void);
void printTerm (int address, int input);
void printCommand (void);
void printBigCell (void);
void printInfo ();
#endif