# Makefile for Multithreaded Merge Sort (Lab 4 - Part 1)

CC = gcc
CFLAGS = -Wall -pthread
TARGET = merge_sort
SRC = merge_sort.c

all_merge_sort: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run_merge_sort: $(TARGET)
	./$(TARGET)

clean_merge_sort:
	rm -f $(TARGET)
