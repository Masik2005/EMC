#ifndef VARIABLE_H
#define VARIABLE_H
#define N 128

#define FLAG_ZERO 0x01     // флаг нуля
#define FLAG_OVERFLOW 0x02 // флаг переполнения
#define FLAG_NEGATIVE 0x04 // флаг отрицания
#define FLAG_CARRY 0x08    // флаг перемещения
#define REG_COUNT 4 // количество флагов которое используем
#define INVALID_REGISTR -1

#define COMMAND_BITS 4
#define OPERAND_BITS 8
#define SIGN_BITS 1

#define MAX_HISTORY 100

#define MAX_COMMAND (1 << COMMAND_BITS) - 1 // 15
#define MAX_OPERAND (1 << OPERAND_BITS) - 1 // 255
extern int flags;                           // Регистр флагов
extern int Accumulator;                     // Аккумулятор
extern int CounterForComand;                // Счетчик команд
extern int RAM[N];
extern char history[][50]; // Массив строк для хранения истории
extern int history_index; // Индекс для следующей записи в историю

#endif
