.PHONY: all run

all: lab3.exe
lab3.exe: main.o queue.o sort.o
	gcc main.o queue.o sort.o -o lab3.exe
main.o: main.c queue.h sort.h
	gcc -c main.c -o main.o
queue.o: queue.c queue.h
	gcc -c queue.c -o queue.o
sort.o: sort.c sort.h queue.h
	gcc -c sort.c -o sort.o
run: lab3.exe
	.\lab3.exe
