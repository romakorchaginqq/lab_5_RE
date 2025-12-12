obi: main.o OBI.o
	gcc main.o OBI.o -o obi

main.o: main.c OBI.h
	gcc -c main.c

OBI.o: OBI.c OBI.h
	gcc -c OBI.c

clean:
	rm -f * .o obi

run: obi
	./obi

