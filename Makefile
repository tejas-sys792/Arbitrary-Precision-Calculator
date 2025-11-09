a.out : main.o sum.o sub.o mul.o div.o buffer.o
	gcc -o $@ $^
main.o : main.c
	gcc -c main.c -o main.o
sum.o : sum.c 
	gcc -c sum.c -o sum.o
sub.o : sub.c 
	gcc -c sub.c -o sub.o
mul.o : mul.c
	gcc -c mul.c -o mul.o
div.o : div.c
	gcc -c div.c -o div.o
buffer.o : buffer.c
	gcc -c buffer.c -o buffer.o
clean :
	rm *.o $@ 