CFLAGS = -Wall -Wextra -std=c99

LIB_DIR = mySimpleComputer
SRC_DIR = console
INCLUDE_DIR = include
TERM_DIR = myTerm
CHARS_DIR = myBigChars
KEYS_DIR = myReadKey

FONT_GEN = $(SRC_DIR)/font
FONT_BIN = $(SRC_DIR)/font.bin

LIB_OBJS = $(LIB_DIR)/mySimpleComputer.o \
           $(LIB_DIR)/mySimpleComputer2.o \
           $(LIB_DIR)/mySimpleComputer3.o \
           $(LIB_DIR)/mySimpleComputer4.o \
           $(TERM_DIR)/myTerm.o \
           $(CHARS_DIR)/myBigChars.o \
		   $(KEYS_DIR)/myReadKey.o \

all: $(SRC_DIR)/pr01 $(FONT_BIN)

format:
	find . -type f \( -name '*.c' -o -name '*.h' \) | xargs clang-format --style=GNU -i --verbose

$(SRC_DIR)/pr01: $(SRC_DIR)/pr01.o $(LIB_OBJS) $(TERM_DIR)/myTerm.o $(CHARS_DIR)/myBigChars.o $(KEYS_DIR)/myReadKey.o
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -o $@ $^

$(FONT_BIN): $(SRC_DIR)/font.c $(CHARS_DIR)/myBigChars.o $(TERM_DIR)/myTerm.o
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -o font_generator $(SRC_DIR)/font.c $(CHARS_DIR)/myBigChars.o $(TERM_DIR)/myTerm.o
	./font_generator
	mv font.bin $(FONT_BIN)

$(SRC_DIR)/pr01.o: $(SRC_DIR)/pr01.c
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

$(LIB_DIR)/mySimpleComputer.o: $(LIB_DIR)/mySimpleComputer.c $(INCLUDE_DIR)/mySimpleComputer.h
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

$(LIB_DIR)/mySimpleComputer2.o: $(LIB_DIR)/mySimpleComputer2.c $(INCLUDE_DIR)/mySimpleComputer.h
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

$(LIB_DIR)/mySimpleComputer3.o: $(LIB_DIR)/mySimpleComputer3.c $(INCLUDE_DIR)/mySimpleComputer.h
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

$(LIB_DIR)/mySimpleComputer4.o: $(LIB_DIR)/mySimpleComputer4.c $(INCLUDE_DIR)/mySimpleComputer.h
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

$(TERM_DIR)/myTerm.o: $(TERM_DIR)/myTerm.c $(INCLUDE_DIR)/myTerm.h
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

$(CHARS_DIR)/myBigChars.o: $(CHARS_DIR)/myBigChars.c $(INCLUDE_DIR)/myBigChars.h
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

$(KEYS_DIR)/myReadKey.o: $(KEYS_DIR)/myReadKey.c $(INCLUDE_DIR)/myReadKey.h
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c -o $@ $<

clean:
	rm -f $(LIB_DIR)/*.o $(SRC_DIR)/*.o $(SRC_DIR)/pr01 $(TERM_DIR)/*.o $(CHARS_DIR)/*.o $(FONT_BIN) font_generator

run:
	$(SRC_DIR)/pr01
