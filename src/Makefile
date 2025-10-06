INCLUDEDIR=../include
CFLAGS=-std=c11 -Wall -Wextra -g
CPPFLAGS=-I$(INCLUDEDIR)
CC = gcc

all: takuzu

hitori: takuzu.o grid.o grid_io.o
	$(CC) $(CFLAGS) -o ../hitori $^

hitori.o: takuzu.c $(INCLUDEDIR)/takuzu.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $^

grid.o: grid.c $(INCLUDEDIR)/grid.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $^

grid_io.o: grid_io.c $(INCLUDEDIR)/grid_io.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $^


clean :
	@rm -f *.o ../hitori ../include/*.gch

help :
	@echo "Usage :"
	@echo " make [all]\t\tBuild the software"
	@echo " make help\t\tDisplay this help"

test : 
	@echo *Test à écrire*

.PHONY : all clean help

