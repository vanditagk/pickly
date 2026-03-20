CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -O2
LDFLAGS = -lm

TARGET  = pickly
SRCS    = main.c data.c nn.c cli.c
OBJS    = $(SRCS:.c=.o)

# ── Default target ─────────────────────────────────────────────────────────────
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# ── Compile each .c to .o ──────────────────────────────────────────────────────
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# ── Dependencies ──────────────────────────────────────────────────────────────
main.o: main.c data.h nn.h cli.h
data.o: data.c data.h
nn.o:   nn.c   nn.h data.h
cli.o:  cli.c  cli.h nn.h

# ── Run ────────────────────────────────────────────────────────────────────────
run: $(TARGET)
	./$(TARGET)

# ── Clean ─────────────────────────────────────────────────────────────────────
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
