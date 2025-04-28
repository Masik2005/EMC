#include "../display/src/color.h"
#include <errno.h>
#include <fcntl.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <wchar.h>

int bc_strlen (char *str); // Подсчет символов в UTF-8 строке

int bc_printA (
    char *str); // Вывод строки с использованием альтернативной кодировки

int bc_box (int x1, int y1, int x2, int y2, enum colors box_fg,
            enum colors box_bg, char *header, enum colors header_fg,
            enum colors header_bg); // Вывод рамки с заголовком

int bc_setbigcharpos (int *big, int x, int y,
                      int value); // Отрисовка элемента в большого символа

int bc_printbigchar (int big[2], int x, int y, enum colors fg,
                     enum colors bg); // вывод большого символа

int
bc_getbigcharpos2 (int *big, int x, int y,
                   int *value); // вывод большого символа в полевых условиях

int bc_bigcharwrite (int fd, int *big,
                     int count); // запись большого числа в файл

int bc_bigcharread (int fd, int *big, int need_count,
                    int *count); // чтение большого числа из файла
