CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -g
OBJDIR = build
SRCDIR = console

# Исходные файлы библиотек
LIB_SRCS = $(wildcard myBigChars/*.c myReadKey/*.c mySimpleComputer/*.c myTerm/*.c)
LIB_OBJS = $(patsubst %.c, $(OBJDIR)/%.o, $(LIB_SRCS))

# Основные файлы
SRC = $(SRCDIR)/test.c
OBJ = $(OBJDIR)/test.o
EXE = $(OBJDIR)/test

# Создание папки build
$(OBJDIR):
	mkdir -p $(OBJDIR)

# Форматирование кода
format:
	find . -type f -name "*.[ch]" | xargs clang-format --style=GNU -i --verbose
	git add .
# Компиляция библиотек
$(OBJDIR)/%.o: %.c | $(OBJDIR) format
	$(CC) $(CFLAGS) -c $< -o $@

# Компиляция главного файла
$(OBJ): $(SRC) | $(OBJDIR) format
	$(CC) $(CFLAGS) -c $(SRC) -o $(OBJ)

# Компоновка
$(EXE): $(OBJ) $(LIB_OBJS)
	$(CC) $(OBJ) $(LIB_OBJS) -o $(EXE)

# Запуск
run: $(EXE)
	./$(EXE)

# Очистка
clean:
	rm -rf $(OBJDIR)

.PHONY: clean run format
