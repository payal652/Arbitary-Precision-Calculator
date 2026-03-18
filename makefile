a.out : Main.o Addition.o Subtraction.o Multiplication.o Division.o Dll.o Apc.o
	gcc -o a.out Main.o Addition.o Subtraction.o Multiplication.o Division.o Dll.o Apc.o
Main.o : Main.c
	gcc -c Main.c
Addition.o : Addition.c
	gcc -c Addition.c
Subtraction.o : Subtraction.c
	gcc -c Subtraction.c
Multiplication.o : Multiplication.c
	gcc -c Multiplication.c
Division.o : Division.c
	gcc -c Division.c
Dll.o : Dll.c
	gcc -c Dll.c
Apc.o : Apc.c
	gcc -c Apc.c
clean :
	rm *.exe *.o
