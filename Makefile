opt = -c -Wall -Wextra

main.exe : main.o client.o pub.o utils.o
	gcc -o main.exe main.o client.o pub.o utils.o

main.o : main.c
	gcc ${opt} main.c

pub.o : pub.c pub.h utils.h
	gcc ${opt} pub.c

client.o : client.c client.h utils.h
	gcc ${opt} client.c

utils.o : utils.c utils.h
	gcc ${opt} utils.c

clean :
	rm -f *.o *.exe