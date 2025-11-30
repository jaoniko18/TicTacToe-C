CC = gcc
CFLAGS = -Wall -Wextra
OBJ = main.o game.o minmax.o 

all: tictactoe

tictactoe: $(OBJ)
	$(CC) $(CFLAGS) -o tictactoe $(OBJ)

main.o: main.c game.h minmax.h
	$(CC) $(CFLAGS) -c main.c

game.o: game.c game.h
	$(CC) $(CFLAGS) -c game.c

minmax.o: minmax.c minmax.h game.h
	$(CC) $(CFLAGS) -c minmax.c

clean:
	rm -f *.o tictactoe
