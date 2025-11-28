#ifndef LISTA_H
#define LISTA_H

#include <stdio.h>
#include "../nodos/nodo.h"

typedef struct
{
    Nodo *inicio;       // CORRECCIÓN: mayúscula y punto y coma
    int cant;
    void (*imprimir)(void*);
    int  (*comparar)(void*, void*);
} Lista;

void borrarLista(Lista *lista);
void borrarDato(Lista *lista, void* dato);
void* buscarDato(Lista lista, void* dato);
void insertarOrdenado(Lista *lista, void* dato);
void mostrarLista(Lista lista);
void insertarFinal(Lista *lista, void* dato);
void insertarInicio(Lista *lista, void* dato);
void insertarEnPosicion(Lista *lista, void* dato, int pos);
void eliminarEnPosicion(Lista *lista, int pos);
void reordenar(Lista *listaOrigen, int (comparar)(void*, void*));


#endif
