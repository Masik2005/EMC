CC = gcc
CFLAGS = -Wall -Wextra -Werror

LIB_DIR = mySimpleComputer
SRC_DIR = console
INCLUDE_DIR = include

all: $(SRC_DIR)/pr01

format:
	find . -type f \( -name '*.c' -o -name '*.h' \) | xargs clang-format --style=GNU -i --verbose

$(SRC_DIR)/pr01: $(SRC_DIR)/pr01.o $(LIB_DIR)/mySimpleComputer1.o $(LIB_DIR)/mySimpleComputer2.o $(LIB_DIR)/mySimpleComputer3.o $(LIB_DIR)/mySimpleComputer4.o
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -o $@ $^

$(SRC_DIR)/pr01.o: $(SRC_DIR)/pr01.c
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

$(LIB_DIR)/mySimpleComputer1.o: $(LIB_DIR)/mySimpleComputer1.c $(INCLUDE_DIR)/mySimpleComputer.h
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

$(LIB_DIR)/mySimpleComputer2.o: $(LIB_DIR)/mySimpleComputer2.c $(INCLUDE_DIR)/mySimpleComputer.h
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

$(LIB_DIR)/mySimpleComputer3.o: $(LIB_DIR)/mySimpleComputer3.c $(INCLUDE_DIR)/mySimpleComputer.h
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

$(LIB_DIR)/mySimpleComputer4.o: $(LIB_DIR)/mySimpleComputer4.c $(INCLUDE_DIR)/mySimpleComputer.h
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

clean:
	rm -f $(LIB_DIR)/*.o $(SRC_DIR)/*.o $(SRC_DIR)/pr01

run:
	make clean
	make 
	$(SRC_DIR)/pr01