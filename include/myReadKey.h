#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#ifndef MYREADKEY_H
#define MYREADKEY_H

enum keys
{
    KEY_LETTER, // Буквенно-цифровые символы
    KEY_F5,     // F5
    KEY_F6,     // F6
    KEY_UP,     // Стрелка вверх
    KEY_DOWN,   // Стрелка вниз
    KEY_LEFT,   // Стрелка влево
    KEY_RIGHT,  // Стрелка вправо
    KEY_ENTER,  // Enter
    KEY_ESC,    // Escape
    KEY_UNKNOWN // Неизвестная клавиша
};

static struct
{
    char letter; // Сохраненный символ (если KEY_LETTER)
} key_extra_info;

int rk_readkey (enum keys *key); // определяет что за клавиша нажата

int rk_mytermsave (void); // сохраняет настройки терминала

int rk_mytermrestore (void); // восстанавливает настройи терминала

// управляет режимами терминала:
// regime: 1 - неканонический режим, 0 - канонический
// vtime и vmin: параметры таймаута для неканонического режима
// echo: 0 - отключить эхо, 1 - включить
// sigint: 0 - отключить обработку Ctrl+C, 1 - включить
int rk_mytermregime (int regime, int vtime, int vmin, int echo, int sigint);

// безопасный ввод числового значения:
// Читает только цифры
// Поддерживает бекспес для исправления
// Имеет таймаут (в десятых долях секунды)
// Возвращает:
// 0 при успешном вводе
//-1 при ошибке
//-2 при таймауте
int rk_readvalue (int *value, int timeout);

// доп функции
char rk_get_letter (); // Функция для получения символа (если была нажата
                       // буква/цифра)
void rk_clear_letter (); // Функция для очистки сохраненного символа

#endif