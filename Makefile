CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
TARGET = bin/simplesh
SOURCES = src/main.c src/signals.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	mkdir -p bin
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

test: $(TARGET)
	@bash run_all_tests.sh

clean:
	rm -rf bin
