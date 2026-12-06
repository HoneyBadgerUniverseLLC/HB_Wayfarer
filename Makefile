CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -std=c99
.PHONY: test clean
test: build/test-life
	./build/test-life
build/test-life: src/life.c tests/test_life.c
	mkdir -p build
	$(CC) $(CFLAGS) src/life.c tests/test_life.c -o $@
clean:
	rm -f build/test-life
