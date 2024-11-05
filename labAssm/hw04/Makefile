CC=gcc
CFLAGS=-Wall -Werror -pedantic -std=c99 -O2
TARGET=main

bin: $(TARGET)

calculator.o: calculator.c
	$(CC) -c calculator.c $(CFLAGS) -o calculator.o

main.o: main.c
	$(CC) -c  main.c $(CFLAGS) -o main.o

$(TARGET): main.o calculator.o
	$(CC) main.o calculator.o -o $(TARGET)

clean:
	rm main.o calculator.o main
