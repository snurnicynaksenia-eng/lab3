CFLAGS = -Wall -Wextra

lab3: main.o fileio.o stack.o sort.o
	gcc main.o fileio.o stack.o sort.o -o lab3

main.o: main.c stack.h fileio.h sort.h timer.h
	gcc $(CFLAGS) -c main.c

stack.o: stack.c stack.h
	gcc $(CFLAGS) -c stack.c

fileio.o: fileio.c fileio.h
	gcc $(CFLAGS) -c fileio.c

sort.o: sort.c sort.h
	gcc $(CFLAGS) -c sort.c

clean:
	rm -f *.o lab3.exe

run: lab3
	./lab3.exe	