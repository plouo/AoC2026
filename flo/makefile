flo : main.exe

clean : 
	del *.o

main.exe : vector.o fichiers.o list.o tree.o main.o
	gcc -o main.exe fichiers.o vector.o list.o tree.o main.o


fichiers.o : fichiers.c
	gcc -c fichiers.c


vector.o : vector.c
	gcc -c vector.c

list.o : list.c
	gcc -c list.c

tree.o : tree.c
	gcc -c tree.c


main.o : main.c
	gcc -o main.o -c main.c