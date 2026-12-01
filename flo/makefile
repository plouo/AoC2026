flo : main.exe

clean : 
	del *.o

main.exe : vector.o fichiers.o main.o
	gcc -o main.exe fichiers.o vector.o main.o


fichiers.o : fichiers.c
	gcc -c fichiers.c


vector.o : vector.c
	gcc -c vector.c

main.o : main.c
	gcc -o main.o -c main.c