# Builds and tests every lab. Each folder has its own test driver.
CC     = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -O2 -g

TESTS = basics/test arrays-and-strings/test structs-and-unions/test

all: $(TESTS)

basics/test: basics/mylib.c basics/mylib.h basics/driver.c
	$(CC) $(CFLAGS) basics/mylib.c basics/driver.c -o $@

arrays-and-strings/test: arrays-and-strings/arraylib.c arrays-and-strings/arraylib.h arrays-and-strings/driver.c
	$(CC) $(CFLAGS) arrays-and-strings/arraylib.c arrays-and-strings/driver.c -o $@

structs-and-unions/test: structs-and-unions/typelib.c structs-and-unions/typelib.h structs-and-unions/driver.c
	$(CC) $(CFLAGS) structs-and-unions/typelib.c structs-and-unions/driver.c -o $@

check: $(TESTS)
	@for t in $(TESTS); do echo "== $$(dirname $$t)"; ./$$t | tail -1; done

valgrind: $(TESTS)
	@for t in $(TESTS); do echo "== $$(dirname $$t)"; \
	    valgrind -q --leak-check=full --error-exitcode=1 ./$$t > /dev/null && echo "no memory errors"; done

clean:
	rm -f $(TESTS)

.PHONY: all check valgrind clean
