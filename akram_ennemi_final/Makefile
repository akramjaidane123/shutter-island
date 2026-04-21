prog:main.o joueur.o ennemi.o bg.o
	gcc main.o joueur.o ennemi.o bg.o -o prog -lSDL2 -lSDL2_image -lSDL2_ttf -lm

main.o:main.c
	gcc -c main.c

joueur.o:joueur.c joueur.h
	gcc -c joueur.c

ennemi.o:ennemi.c ennemi.h
	gcc -c ennemi.c

bg.o:bg.c bg.h
	gcc -c bg.c

clean:
	rm -f *.o prog