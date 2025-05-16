#!/bin/bash

# Выводим заголовок
echo "Коды символов:"
echo "---------------"

# Функция для вывода кода символа
show_code() {
    local char=$1
    printf "%-5s -> HEX: %-4s | DEC: %-3d | OCT: %-4o\n" \
           "'$char'" \
           $(printf "%x" "'$char'") \
           "'$char'" \
           "'$char'"
}

# Заглавные буквы A-Z
echo "Заглавные буквы (A-Z):"
for char in {A..Z}; do
    show_code "$char"
done
echo

# Строчные буквы a-z
echo "Строчные буквы (a-z):"
for char in {a..z}; do
    show_code "$char"
done
echo

# Цифры 0-9
echo "Цифры (0-9):"
for char in {0..9}; do
    show_code "$char"
done
echo

# Спецсимволы
echo "Спецсимволы:"
show_code "+"
show_code "-"
