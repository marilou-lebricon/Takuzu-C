INCLUDEDIR=../include
CFLAGS=-std=c11 -Wall -Wextra -g
CPPFLAGS=-I$(INCLUDEDIR)
CC = gcc
LDFLAGS=

all: takuzu

takuzu: takuzu.o grid.o grid_io.o heuristics.o generate.o solver.o
	$(CC) $(CFLAGS) -o ../takuzu $^

takuzu.o: takuzu.c $(INCLUDEDIR)/takuzu.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c takuzu.c

grid.o: grid.c $(INCLUDEDIR)/grid.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c grid.c

grid_io.o: grid_io.c $(INCLUDEDIR)/grid_io.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c grid_io.c

heuristics.o: heuristics.c $(INCLUDEDIR)/heuristics.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c heuristics.c

generate.o: generate.c $(INCLUDEDIR)/generate.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c generate.c

solver.o: solver.c $(INCLUDEDIR)/solver.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c solver.c

clean :
	@rm -f *.o ../takuzu

help :
	@echo "Usage :"
	@echo " make [all]\t\tBuild the software"
	@echo " make help\t\tDisplay this help"

test : 
	@echo *Test à écrire*

.PHONY : all clean help

