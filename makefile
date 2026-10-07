CFLAGS = -g -Wall
CC = g++

mt-collatz: mt-collatz.cpp
	$(CC) $(CFLAGS) -o mt-collatz mt-collatz.cpp -lpthread

.PHONY: clean
clean:
	rm -f mt-collatz