all:
	gcc -c stack.c
	ar r stack.a stack.o
	gcc -c graph.c -lm
	gcc -std=c11 -Werror -Wall -Wextra graph.o -L. -l:stack.a -o ../build/graph -lm

clean:
	rm -rf *.a *.o ../build/*