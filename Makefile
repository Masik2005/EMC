compiler = gcc
flag = -Wall -Werror -Wextra -std=c11
SRC = console/
OBJ = obj/

check_format:
	find . -type f \( -name "*.c" -o -name "*.h" \) -exec clang-format -i {} +

$(OBJ):
	mkdir -p $(OBJ)

$(OBJ)/%.o: $(SRC)%.c | $(OBJ)
	$(compiler) $(flag) -c $< -o $@

build: $(OBJ) $(patsubst $(SRC)%.c, $(OBJ)/%.o, $(wildcard $(SRC)*.c))
	$(compiler) $(flag) $(OBJ)/*.o -o main

start: check_format build
	./main

clean:
	rm -rf main 
	rm -rf $(OBJ)
