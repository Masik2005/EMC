compiler = gcc
flag = -Wall -Werror -Wextra -std=c11
directory = console/

all: main

main.o: $(directory)main.c
	$(compiler) $(flag) -c $(directory)main.c -o main.o

main: main.o
	$(compiler) $(flag) -o main main.o

start: main
	find . -type f \( -name "*.c" -o -name "*.h" \) -exec clang-format -i {} +
	./main

clean:
	rm -f main main.o
