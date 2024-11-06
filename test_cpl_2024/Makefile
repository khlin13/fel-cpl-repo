CC=gcc
CFLAGS=-Wall -std=c99 -pedantic
TARGET=main

bin: $(TARGET)

translate.o: translate.c
	$(CC) -c translate.c $(CFLAGS) -o translate.o

main.o: main.c
	$(CC) -c  main.c $(CFLAGS) -o main.o

$(TARGET): main.o translate.o
	$(CC) main.o translate.o -o $(TARGET)

clean:
	rm main.o translate.o main
