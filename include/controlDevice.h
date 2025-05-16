#include "../display/src/control.h"
#include "../display/src/ellement/include.h"
#include "myReadkey.h"
#include <sys/select.h>
#include <sys/time.h>
#include <sys/types.h>

#ifndef CONTROLDEVICE_H
#define CONTROLDEVICE_H

void Ox01 ();
void Ox0A (int operand);
void Ox0B (int operand);
void Ox14 (int *NumberAccumulator, int operand);
void Ox15 (int *NumberAccumulator, int operand);
void Ox1E (int *NumberAccumulator, int operand);
void Ox1F (int *NumberAccumulator, int slovo);
void Ox20 (int *NumberAccumulator, int slovo);
void Ox21 (int *NumberAccumulator, int slovo);
void Ox28 (int *NumberItem, int operand);
void Ox29 (int *NumberItem, int operand, int *NumberAccumulator);
void Ox2A (int *NumberItem, int operand, int *NumberAccumulator);
void Ox2B (int *EXIT);
void Ox3E (int operand, int *NumberAccumulator);
void Ox3F (int operand, int *NumberAccumulator);

int rk_kbhit (); // проверка была ли нажата кнопка
void CU (int *numberItem); // переключает ячейку
int ALU (int *numberItem, int *NumberAccumulator, int *exit); // сама логика

void CleanDispl ();

#endif