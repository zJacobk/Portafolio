#ifndef NODO_ARBOL
#define NODO_ARBOL

#include <stdlib.h>

typedef struct nodoArbol {
    void *dato;              
    struct nodoArbol *izq;   
    struct nodoArbol *dch;   
} NodoA;

NodoA* crearNodoA(void *dato);

#endif