cflags = -Wall -Werror -pedantic -std=c99 -O2
dflags = -Wall -Werror -pedantic -std=c99 -g

# --- LÍNEAS CORREGIDAS ---
# Estas son las rutas correctas desde la carpeta 'practica2'
includes = -I ../captura -I ../Estructuras/listadoble -I ../Estructuras/nododoble

libs = ../../lib -lCaptura -lListaDoble
source = $(wildcard *.c)
output = ../../bin/practica2

build:
	gcc $(cflags) $(source) -o $(output) $(includes) -L $(libs)
	@echo "Compilo Exitosamente!!!"