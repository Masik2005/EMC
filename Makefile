compiler = gcc
flag = -Wall -Werror -Wextra -std=c11
directory = console/

all:
	$(compiler) $(flag=) $(directory)*.c -o main

start:
	find . -type f \( -name "*.c" -o -name "*.h" \) -exec clang-format -i {} +
	$(compiler) $(flag=) $(directory)*.c -o main
	./main

clean:
	rm -rf main
