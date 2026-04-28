all: hello program

hello: hello.o
	gcc hello.o -o hello

hello.o: hello.c
	gcc -c hello.c


program: main.o greet.o
	gcc main.o greet.o -o program
	
main.o: main.c
	gcc -c main.c

greet.o: greet.c
	gcc -c greet.c
	
clean:
	rm -f *.o program
