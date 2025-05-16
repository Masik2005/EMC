#include "../../../include/myBigChars.h"
#include "../../../include/myReadkey.h"
#include "../../../include/mySimpleComputer.h"
#include "../../../myBigChars/font/font.h"
#include "../../../mySimpleComputer/src/variable.h"

#include <ctype.h>
#include <dirent.h>
#include <locale.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#ifndef ELLEMENT
#define ELLEMENT

// BATTERY_H
void Batery (int num);

// BIG_NUMBERS_H
void printBigNumbers (char filename[50], int x, int y);
void Ramka (int NumberItem);
void BigNumbers (int NumberItem);

// COUNT_COMMAND_H
void ContCommand (int CountCommand, int NumberItem);
void Command (int numberCommand);

// FORMAT_H
int DEC_char_to_int_7bit (const char input[100]);
int DEC_char_to_int_15bit (const char input[100]);
void bin_to_hex (const char mas[7], char out[3]);
void decimalToOctal (int num, char *result);
char *int_to_string (int num);
char *intToString (int num);
void hexMinus (char *mas, int k);
char *decimalToBinary (int num);
char *binReverse (char *input);
void Format (int numberItem);
int hex_to_dec (const char mas[6]);
void decimalToHexWindow (int num, char *result);
int binary_to_decimal (const char *binary_str);
int hexCommandToInt (const char command[3]);
int commandBIN_toDEC (const char *binary_str);

// IN_OUT_H
#define MAX_INPUT_LENGTH 100
#define INPUT_Y 27
#define INPUT_X 11
int comp (const void *a, const void *b);
void generateItem (int mas[], int k, int NumberItem);
void RamkaIN_OUT (int shift_x);
void In_Out (int k, int indexSymbol[]);
void PicturePole (void);
void PictureSaveANDLoad (void);
void PictureSaveANDLoadReturn (void);
void get_input_string (char *buffer); // ввод названия файла

// KEYBOARD_H
void keyboard (int shift_x);

// OBRABOTKAMAS_H
void nullMas (void);                               // зануляет RAM
void create_to_memory_file (const char *filename); // создание файлов
void record_to_memory_file (const char *filename); // загрузка данных в файлы
void load_to_memory_file (const char *filename); // выгрузка данных из файлов
int bin_to_decimal (const char *bin); // для перевода введённого числа
int hex_to_bin7 (const char a[3],
                 char bin_a[8]); // перевод 2 значного числа 16 ричной системы
int load_value (int NumberItem, int *error);
void CleanDisplFull ();

// RAM_H
extern char masHEX[128][6];
void decimalToHex (int num, char *result); // конвертирует запусь приходящуюю
                                           // из mySimplCom в 16-ричный вид
void OperativaZnac ();           // генерирует значения
void Opetariva (int numberItem); // вывод

// REGISTER_FLAG_H
void RegisterFlag (int numberItem, int error, int T);
void printFlagsDisplay (int numberItem, int error, int T);
int CheckError ();
int CheckErrorCommand (int n);

// CACHE_H
extern int СacheFrequency[13];
char *append_colon (const char *str); // добавляет : к номеру строки
void initializingСache ();
void CacheRAMKA ();
int Cache ();
#endif
