

CC = gcc

CFLAGS = -Wall -pthread
MERGE_TARGET = merge_sort
SRC = Merge_sort.c

all_merge_sort: $(MERGE_TARGET)

$(MERGE_TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(MERGE_TARGET) $(SRC)
	./$(MERGE_TARGET)


all_matrix: Matrix_Multiplication.c
	$(CC) $(CFLAGS) -o matrix Matrix_Multiplication.c
	./matrix



clean:
	rm -f $(MERGE_TARGET)
	rm -f matrix