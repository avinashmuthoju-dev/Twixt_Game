CC=gcc
CFLAGS=-Wall -Wextra

OBJS=main.o board.o links.o game.o

all: game

game: $(OBJS)
	$(CC) $(CFLAGS) -o game $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o game
