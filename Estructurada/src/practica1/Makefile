cflags = -Wall -Werror -pedantic -std=c99 -O2
includes = -I ../Estructuras/lista -I ../Estructuras/nodos
libs = -L ../../lib -lLista
source = $(wildcard *.c)
output = ../../bin/practica1

build:
	gcc $(cflags) $(source) -o $(output) $(includes) $(libs)
	@echo "Compilo Exitosamente!!!"