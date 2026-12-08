
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
TARGET = tracker

.PHONY: all run clean

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET) -lm

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
