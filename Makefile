opt = -c -Wall -Wextra

main.exe : main.o client.o pub.o utils.o gestionClient.o
	gcc -o main.exe main.o client.o pub.o utils.o gestionClient.o

main.o : main.c
	gcc ${opt} main.c

pub.o : pub.c pub.h utils.h
	gcc ${opt} pub.c

client.o : client.c client.h utils.h
	gcc ${opt} client.c

gestionClient.o : gestionClient.c gestionClient.h client.h
	gcc ${opt} gestionClient.c

utils.o : utils.c utils.h
	gcc ${opt} utils.c

clean :
	rm -f *.o *.exe