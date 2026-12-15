opt = -c -Wall -Wextra

main.exe : ./build/main.o ./build/client.o ./build/pub.o ./build/table.o ./build/commande.o ./build/utils.o ./build/gestionDeClient.o ./build/barman.o ./build/serveur.o ./build/produit.o ./build/carte.o ./build/log.o
	gcc -o main.exe ./build/main.o ./build/client.o ./build/pub.o ./build/table.o ./build/commande.o ./build/utils.o ./build/gestionDeClient.o ./build/barman.o ./build/serveur.o ./build/produit.o ./build/carte.o ./build/log.o -lpthread

./build/main.o : ./src/main.c
	gcc ${opt} ./src/main.c -o ./build/main.o

./build/pub.o : ./src/pub.c ./include/pub.h ./include/table.h ./include/utils.h ./include/carte.h ./include/log.h
	gcc ${opt} ./src/pub.c -o ./build/pub.o 

./build/table.o : ./src/table.c ./include/table.h ./include/commande.h ./include/utils.h
	gcc ${opt} ./src/table.c -o ./build/table.o

./build/commande.o : ./src/commande.c ./include/commande.h ./include/produit.h ./include/utils.h
	gcc ${opt} ./src/commande.c -o ./build/commande.o

./build/produit.o : ./src/produit.c ./include/produit.h
	gcc ${opt} ./src/produit.c -o ./build/produit.o

./build/client.o : ./src/client.c ./include/client.h ./include/utils.h
	gcc ${opt} ./src/client.c -o ./build/client.o

./build/gestionDeClient.o : ./src/gestionDeClient.c ./include/gestionClient.h ./include/client.h ./include/log.h ./include/utils.h
	gcc ${opt} ./src/gestionDeClient.c -o ./build/gestionDeClient.o

./build/utils.o : ./src/utils.c ./include/utils.h
	gcc ${opt} ./src/utils.c -o ./build/utils.o

./build/serveur.o : ./src/serveur.c ./include/serveur.h ./include/pub.h ./include/table.h ./include/commande.h  ./include/log.h
	gcc ${opt} ./src/serveur.c -o ./build/serveur.o

./build/barman.o : ./src/barman.c ./include/barman.h ./include/commande.h ./include/produit.h ./include/log.h
	gcc ${opt} ./src/barman.c -o ./build/barman.o

./build/carte.o : ./src/carte.c ./include/carte.h ./include/produit.h
	gcc ${opt} ./src/carte.c -o ./build/carte.o

./build/log.o : ./src/log.c ./include/log.h
	gcc ${opt} ./src/log.c -o ./build/log.o

clean :
	rm -f ./build/*.o *.exe
	rm -f ./logs/*.log