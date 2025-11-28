#include <stdio.h>
#include <stdlib.h>

#include "lista.h"
#include "../nodos/nodo.h"

void borrarLista(Lista *lista)
{
	Nodo *actual,*anterior = NULL;
	for( actual = lista->inicio ; actual!=NULL ;  )
	{
		anterior = actual;
		actual = actual->sig;
		free(anterior);		
	}
	lista->inicio = NULL;
	lista->cant = 0;		
}

void borrarDato(Lista *lista,void* dato)
{
	Nodo *actual,*anterior = NULL;
	for( actual = lista->inicio ; actual!=NULL ;  actual = actual->sig)
	{
		if(lista->comparar(dato,actual->dato) == 0)
		{
			if(anterior!=NULL)
				anterior->sig = actual->sig;
			else
				lista->inicio = actual->sig;
			free(actual);
			lista->cant--;
			break;			
		}		
		anterior = actual;
	}	
}

void* buscarDato(Lista lista,void *dato)
{
	Nodo *actual;
	for( actual = lista.inicio ; actual!=NULL ;  actual = actual->sig)
	{
		if( lista.comparar(dato,actual->dato) == 0)
		{
			return actual->dato;
		}
	}	
	return NULL;
	
}

void insertarOrdenado(Lista *lista, void *dato)
{
    Nodo *nuevo = crearNodo(dato);
    
 
    if (lista->inicio == NULL) 
	{
        lista->inicio = nuevo;
        lista->cant++;
        return; 
    }

    Nodo *actual = lista->inicio;
    Nodo *anterior = NULL;


    while (actual != NULL) {

        if (lista->comparar(dato, actual->dato) == -1) {

            if (anterior == NULL) {
                nuevo->sig = actual;
                lista->inicio = nuevo;
            } 
            else {
                nuevo->sig = actual;
                anterior->sig = nuevo;
            }
            lista->cant++;
            return;
        }
        anterior = actual;
        actual = actual->sig;
    }
    

    anterior->sig = nuevo;
    nuevo->sig = NULL;
    lista->cant++;
}


void mostrarLista(Lista lista)
{
	Nodo *p;	
	printf("\n Lista[%d]: ",lista.cant);
	for( p = lista.inicio ;  p!=NULL ; p = p->sig  )
	{
		printf(" ");
		lista.imprimir(p->dato);
		printf("->");
	}
	printf("NULL");
}

void insertarFinal(Lista *lista,void* dato)
{

	Nodo *nuevo = crearNodo(dato);
	if(lista->inicio == NULL && lista->cant == 0)
	{

		lista->inicio = nuevo;
	}
	else
	{
		Nodo *p;
		for( p = lista->inicio ;  p!=NULL ; p = p->sig  )
		{
			if(p->sig == NULL)
			{
				p->sig = nuevo;
				break;
			}
		}
	}
	lista->cant++;
}



void insertarInicio(Lista *lista,void* dato)
{
	Nodo *nuevo = crearNodo(dato);
	nuevo->sig = lista->inicio;
	lista->inicio = nuevo;	
	lista->cant++;
}

void insertarEnPosicion(Lista *lista,void* dato,int pos)
{	
	if( pos==0 ||(pos > 0  && pos <= lista->cant ))
	{			
		Nodo *anterior ,*actual;
		anterior = NULL;
		actual = lista->inicio;
		for (int i=0; i<=lista->cant  ; i++)
		{
			if( i==pos)
			{
				if(anterior == NULL)
				{
					insertarInicio(lista,dato);
					return;
				}
				else
				{
					Nodo *nuevo = crearNodo(dato);
					nuevo->sig = actual;
					anterior->sig = nuevo;
					lista->cant++;
					return;
				
				}
			}
			anterior = actual;
			actual = actual->sig;
		}				
	}	
}


void eliminarEnPosicion(Lista *lista,int pos)
{		
	if( pos==0 ||(pos > 0  && pos < lista->cant ))
	{			
		Nodo *anterior ,*actual;
		anterior = NULL;
		actual = lista->inicio;
		for (int i=0; i<lista->cant  ; i++)
		{
			if( i==pos)
			{
				if(anterior == NULL)
					lista->inicio = actual->sig;
				else
					anterior->sig = actual->sig;
	
				free(actual);
				lista->cant--;
				break;
			}
			anterior = actual;
			actual = actual->sig;
		}			
	}	
}

void reordenar(Lista *listaOrigen,int (*comparar)(void*, void*))
{
	Lista aux; 
	aux.inicio = NULL;
	aux.comparar = comparar; 
	aux.imprimir = listaOrigen->imprimir; 
	aux.cant = 0;
	
	Nodo *actual;
	for( actual = listaOrigen->inicio ; actual!=NULL ; )
	{
		insertarOrdenado ( &aux, actual->dato); 
		actual = actual->sig;
		eliminarEnPosicion(listaOrigen,0);
	}
	listaOrigen->inicio = aux.inicio; 
	listaOrigen->cant = aux.cant;
	listaOrigen->comparar = comparar;
}