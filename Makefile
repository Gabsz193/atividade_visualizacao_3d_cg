all:
	gcc main.c -o main.o -lGLU -lglut -lGL
clean:
	rm -rf *.o