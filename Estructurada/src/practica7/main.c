#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../captura/captura.h"
#include "../Estructuras/pila/pila.h"

#define LONGITUD 64

void imprimirCadena(void *a);
void liberarCadena(void *a);

int main(void)
{
    Pila pila;
    inicializarPila(&pila);
	pila.imprimir = imprimirCadena;

    int opc = 0;

    do {
        printf("---- MENU -----\n");
        printf("[1] Ejercicio\n");
        printf("[2] Salir\n");
        inputEntero("Dame la opcion: ", &opc);

        switch(opc)
        {
            case 1:
                printf("\nInfix a postfix\n");
                tercerEjercicio(&pila);
            break;
            case 2:
                printf("Adios\n");
            break;
            default:
                printf("No\n");
            break;
    }
    } while(opc != 2);

    return 0;
}

void imprimirCadena(void *a)
{
    char *aa = (char*)a;
    printf("%s\n", aa);
}

void liberarCadena(void *a)
{
    char *aa = (char*)a;
    free(aa);
}
