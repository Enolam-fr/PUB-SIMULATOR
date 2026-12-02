opt = -c -Wall -Wextra

main.exe : main.o client.o pub.o
	gcc -o main.exe main.o client.o pub.o

main.o : main.c
	gcc ${opt} main.c

pub.o : pub.c pub.h
	gcc ${opt} pub.c

client.o : client.c client.h
	gcc ${opt} client.c

clean :
	rm -f *.o *.exe