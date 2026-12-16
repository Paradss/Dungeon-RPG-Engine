CC = gcc
CFLAGS = -ansi -Wall
TARGET = game.exe
SRCS = main.c combat.c engine.c inventory.c map.c memory_tracker.c
OBJS = $(SRCS:.c=.o)
HDRS = combat.h engine.h inventory.h map.h memory_tracker.h

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean