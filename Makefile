CC=gcc
#CFLAGS=-Wall -Wextra -Wpedantic -g
#LDFLAGS=-lncurses -lmagic

CFLAGS=-Wall -Wextra -Wpedantic -Wstrict-prototypes -Wmissing-prototypes -g
#LDFLAGS=-lncurses -lmagic -fsanitize=address -fsanitize=undefined
LDFLAGS=-lncurses -lmagic
TARGET=sf

SRCS=$(wildcard src/*.c)
OBJS=$(SRCS:.c=.o)

TEST_SRC=test/fm_draw_entries.c
TEST_OBJ=dir.o mem.o err.o log.o
TEST_BIN=fm_draw_entries

.PHONY: all test clean format

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TEST_OBJ) $(TEST_SRC)
	$(CC) $(CFLAGS) $(TEST_SRC) $(TEST_OBJ) -o $(TEST_BIN) $(TESTLDFLAGS)
	./$(TEST_BIN)
	@rm -f $(TEST_BIN)

debug: $(TARGET)
	$(CC) $(OBJS) $(LDFLAGS) -O0 -o $@
	valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --undef-value-errors=no --log-file=log ./sf

analyze:
	cppcheck --enable=all --suppress=missingIncludeSystem .
	clang --analyze *.c

clean:
	rm -f $(OBJS) $(TARGET)
	rm -f ./asan*

format:
	clang-format -i $(SRCS)
