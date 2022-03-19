CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2

guard: guard.c guard.h main.c
	$(CC) $(CFLAGS) -o guard guard.c main.c

tests: tests.c guard.c guard.h
	$(CC) $(CFLAGS) -o tests tests.c guard.c

check: tests
	./tests

clean:
	rm -f guard tests

game: game.c battle.h guard.c guard.h monitor
	$(CC) $(CFLAGS) -o game game.c guard.c

monitor: monitor.c battle.c battle.h
	$(CC) $(CFLAGS) -o monitor monitor.c battle.c
