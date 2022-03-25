CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2

guard: guard.c guard.h main.c
	$(CC) $(CFLAGS) -o guard guard.c main.c

tests: tests.c guard.c guard.h
	$(CC) $(CFLAGS) -o tests tests.c guard.c

test_battle: test_battle.c battle.c battle.h
	$(CC) $(CFLAGS) -o test_battle test_battle.c battle.c

check: tests test_battle monitor
	./tests
	./test_battle
	python3 test_monitor.py

clean:
	rm -f guard tests game monitor test_battle

game: game.c battle.h guard.c guard.h monitor
	$(CC) $(CFLAGS) -o game game.c guard.c

monitor: monitor.c battle.c battle.h
	$(CC) $(CFLAGS) -o monitor monitor.c battle.c
