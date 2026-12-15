opt = -c -Wall -Wextra

main.exe : ./build/main.o ./build/client.o ./build/pub.o ./build/table.o ./build/commande.o ./build/utils.o ./build/gestionClient.o ./build/barman.o ./build/serveur.o ./build/produit.o ./build/carte.o
	gcc -o main.exe ./build/main.o ./build/client.o ./build/pub.o ./build/table.o ./build/commande.o ./build/utils.o ./build/gestionClient.o ./build/barman.o ./build/serveur.o ./build/produit.o ./build/carte.o

./build/main.o : ./src/main.c
	gcc ${opt} ./src/main.c -o ./build/main.o

./build/pub.o : ./src/pub.c ./include/pub.h ./include/table.h ./include/utils.h ./include/carte.h
	gcc ${opt} ./src/pub.c -o ./build/pub.o 

./build/table.o : ./src/table.c ./include/table.h ./include/commande.h ./include/utils.h
	gcc ${opt} ./src/table.c -o ./build/table.o

./build/commande.o : ./src/commande.c ./include/commande.h ./include/produit.h ./include/utils.h
	gcc ${opt} ./src/commande.c -o ./build/commande.o

./build/produit.o : ./src/produit.c ./include/produit.h
	gcc ${opt} ./src/produit.c -o ./build/produit.o

./build/client.o : ./src/client.c ./include/client.h ./include/utils.h
	gcc ${opt} ./src/client.c -o ./build/client.o

./build/gestionClient.o : ./src/gestionClient.c ./include/gestionClient.h ./include/client.h
	gcc ${opt} ./src/gestionClient.c -o ./build/gestionClient.o

./build/utils.o : ./src/utils.c ./include/utils.h
	gcc ${opt} ./src/utils.c -o ./build/utils.o

./build/serveur.o : ./src/serveur.c ./include/serveur.h ./include/pub.h ./include/table.h ./include/commande.h 
	gcc ${opt} ./src/serveur.c -o ./build/serveur.o

./build/barman.o : ./src/barman.c ./include/barman.h ./include/commande.h ./include/produit.h
	gcc ${opt} ./src/barman.c -o ./build/barman.o
clean :
	rm -f ./build/*.o *.exe
./build/carte.o : ./src/carte.c ./include/carte.h ./include/produit.h
	gcc ${opt} ./src/carte.c -o ./build/carte.o
