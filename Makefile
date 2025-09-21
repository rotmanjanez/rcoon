CFLAGS:=-Wall -Wextra -std=c23
CC:=clang
BUILD_DIR:=build

core:=$(wildcard src/core/*.c)
includes:=$(wildcard include/*.h)

sources=$(core)

core_objs=$(patsubst src/core/%.c,$(BUILD_DIR)/core/%.o,$(core))

all: debug

release: CFLAGS += -O2
release: main

debug: CFLAGS += -g -fsanitize=address -fsanitize=undefined
debug: main

main: src/main.c $(core_objs)
	$(CC) $(CFLAGS) -Iinclude -o $@ $^

$(BUILD_DIR)/%.o: src/%.c $(includes)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -Iinclude -o $@ -c $<

fmt:
	clang-format -i $(sources) tests/*.c tests/*.h

clean:
	rm -drf *.dSYM main tester $(BUILD_DIR)

.PHONY: all clean tests
