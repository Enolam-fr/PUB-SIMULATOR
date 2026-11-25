opt = -c -Wall -Wextra

main.exe : main.o client.o
	gcc -o main.exe main.o client.o

main.o : main.c
	gcc ${opt} main.c

client.o : client.c client.h
	gcc ${opt} client.c
