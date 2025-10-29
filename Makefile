

CC = gcc

CFLAGS = -Wall -pthread
TARGET = merge_sort
SRC = Merge_sort.c

all_merge_sort: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run_merge_sort: $(TARGET)
	./$(TARGET)

clean_:
	rm -f $(TARGET)
