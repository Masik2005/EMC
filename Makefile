compiler = gcc
flag = -Wall -Werror -Wextra -std=c11
directory = console/

check_format:
	find . -type f \( -name "*.c" -o -name "*.h" \) -exec clang-format -i {} +

build: check_format
	$(compiler) $(flag) $(directory)*.c -o main

start: build
	./main

clean:
	rm -rf main

