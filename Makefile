CC = gcc

.c.o:
	$(CC) -c $<

all: dijkstra

dijkstra: dijkstra.o graph.o
	$(CC) -o $@ dijkstra.o graph.o

clean:
	rm -f *.o
	rm -f dijkstra
