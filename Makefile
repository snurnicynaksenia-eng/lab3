CC = gcc
CFLAGS = -Wall -Wextra

lab3: main.o fileio.o stack.o sort.o
	$(CC) main.o fileio.o stack.o sort.o -o lab3

main.o: main.c stack.h fileio.h sort.h timer.h
	$(CC) $(CFLAGS) -c main.c

stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c

fileio.o: fileio.c fileio.h
	$(CC) $(CFLAGS) -c fileio.c

sort.o: sort.c sort.h
	$(CC) $(CFLAGS) -c sort.c

clean:
	rm -f *.o lab3.exe
