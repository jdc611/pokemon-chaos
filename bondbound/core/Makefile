CC ?= cc
CFLAGS ?= -std=c99 -O2 -Wall -Wextra -Werror -pedantic
.PHONY: test clean
test: test_bb
	./test_bb
test_bb: bb.c bb.h bb_palettes.c test_bb.c
	$(CC) $(CFLAGS) bb.c bb_palettes.c test_bb.c -o $@
clean:
	rm -f test_bb
