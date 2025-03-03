all: clang-format --style GNU -i --verbose console/test.c
 gcc console/test.c -o test
run:
 ./test