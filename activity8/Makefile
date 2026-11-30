CC     = gcc
CFLAGS = -Wall -Wextra -g -std=c99

best: main.o record.o tally.o
	$(CC) $(CFLAGS) main.o record.o tally.o -o best

main.o: main.c record.h tally.h
	$(CC) $(CFLAGS) -c main.c

record.o: record.c record.h
	$(CC) $(CFLAGS) -c record.c

tally.o: tally.c tally.h record.h
	$(CC) $(CFLAGS) -c tally.c

clean:
	rm -f best *.o
