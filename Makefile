# Makefile для сборки программы Hello World

CC = gcc
CFLAGS = -Wall -g
OBJ = test.o

# Программа для форматирования
FORMATTER = clang-format

# Шаблон для форматирования
FORMAT_FILES = $(shell find . -type f -name "*.[ch]")

# Цель по умолчанию
all: format test

# Сборка исполнимого файла
test: $(OBJ)
	$(CC) $(OBJ) -o test

# Компиляция исходников в объектные файлы
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Очистка объектных и исполнимых файлов
clean:
	rm -f $(OBJ) test

# Форматирование исходных файлов
format:
	$(FORMATTER) --style=GNU -i --verbose $(FORMAT_FILES)

# Цель для проверки форматирования (выход с ошибкой, если формат не соблюдён)
check-format:
	$(FORMATTER) --style=GNU -n $(FORMAT_FILES)
