CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -g
OBJDIR = build
SRCDIR = console

# Находим все исходные файлы .c и .h
SRC_FILES = $(wildcard $(SRCDIR)/*.c) $(wildcard $(SRCDIR)/*.h)

# Основные файлы
SRC = $(SRCDIR)/test.c
OBJ = $(OBJDIR)/test.o
EXE = $(OBJDIR)/test

# Создание папки build
$(OBJDIR):
	mkdir -p $(OBJDIR)

# Автоформатирование всех C и H файлов
format:
	@echo "Formatting source files..."
	clang-format --style=GNU -i $(SRC_FILES)

# Компиляция главного файла (с автоформатированием)
$(OBJ): $(SRC) | $(OBJDIR)
	make format
	$(CC) $(CFLAGS) -c $(SRC) -o $(OBJ)

# Компоновка (с автоформатированием)
$(EXE): $(OBJ)
	make format
	$(CC) $(OBJ) -o $(EXE)

# Запуск
run: $(EXE)
	./$(EXE)

# Очистка
clean:
	rm -rf $(OBJDIR)

# Полная сборка с автоформатированием
all: format $(EXE)

.PHONY: clean run format
