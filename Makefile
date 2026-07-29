# C++ object model expressed in C (vtables, inheritance, lifetime)
CC = gcc
CFLAGS = -Wall -Wextra -pedantic -g -std=c11
CPPFLAGS = -Isrc
TARGET = run

all: $(TARGET)

$(TARGET): src/cpp2c.c
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o

.PHONY: all run clean
