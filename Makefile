CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
SRCS = $(wildcard src/*.c)
HDRS = $(wildcard src/*.h)

minilang: $(SRCS) $(HDRS) ; $(CC) $(CFLAGS) -o $@ $(SRCS) -lm

clean: ; rm -f minilang

.PHONY: clean
