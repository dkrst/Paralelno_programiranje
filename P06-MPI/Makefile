CC = mpicc
FLAGS = -Wall

TARGETS = dot0 dot1 dot2 dot3 dot4 hello0 hello1

default: dot0

all: $(TARGETS)

hello0: hello0.o
	$(CC) $(FLAGS) hello0.o -o hello0

hello1: hello1.o
	$(CC) $(FLAGS) hello1.o -o hello1

dot0: dot0.o
	$(CC) $(FLAGS) dot0.o -o dot0

dot1: dot1.o
	$(CC) $(FLAGS) dot1.o -o dot1

dot2: dot2.o
	$(CC) $(FLAGS) dot2.o -o dot2

dot3: dot3.o
	$(CC) $(FLAGS) dot3.o -o dot3

dot4: dot4.o
	$(CC) $(FLAGS) dot4.o -o dot4

clean:
	rm -f *~ *.o a.out $(TARGETS) 
.c.o:
	$(CC) $(FLAGS) -c $<
