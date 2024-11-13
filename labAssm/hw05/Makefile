CC=gcc
CFLAGS=-Wall -Werror -std=c99 -pedantic -O2
TARGET=test

bin: $(TARGET)

my_string.o: my_string.c
	$(CC) -c my_string.c $(CFLAGS) -o my_string.o

test.o: test.c
	$(CC) -c  test.c $(CFLAGS) -o test.o

$(TARGET): test.o my_string.o
	$(CC) test.o my_string.o -o $(TARGET)

clean:
	rm test.o my_string.o test
