#include "cola.h"
#include <stdio.h>

/*
void escanearArticulo(Cola *cola)
{
    void *dato = peekC(*cola);      // obtener el dato del primer nodo
	if(vaciaC(*cola)){
		return; 
	}

    int *articulos =(int*)dato;   //casteo
    (*articulos)--;                

    if (*articulos == 0)                      
    {
        free(articulos);           
        dequeue(cola);              
    }
}
*/

void escanear(Cola *cola) //Funcion para escanear y si mira que no hay articulos se borra el cliente
{
	if(vaciaC(*cola)){
		return; 
	}
		int* articulos = ((int*)cola->inicio->dato);
		(*articulos)--;

		    if ((*articulos) == 0){
				free(articulos);
        		free(dequeue(cola)); 
			}	
}

Cola inicializarCola(void)
{
	return (Cola) {NULL,NULL,-1,0,NULL,NULL};
}

int llenaC(Cola cola)
{
	return cola.capacidad==cola.cantidad;
}

int vaciaC(Cola cola)
{	
	return (cola.inicio==NULL && cola.cantidad==0);
}

void enqueue(Cola *cola ,void *dato)
{	
	if(llenaC(*cola))return;//OVERFLOW
	Nodo *nodo = crearNodo(dato);
	if(vaciaC(*cola))
		cola->inicio = cola->fin = nodo;
	else
	{
		cola->fin->sig = nodo;
		cola->fin = nodo;
	}
	cola->cantidad++;	
}
void* peekC(Cola cola)
{	
	if(vaciaC(cola))	return NULL;
	return cola.inicio->dato;
}

void* dequeue(Cola *cola)
{	
	if(vaciaC(*cola)) return NULL; //UNDERFLOW
	Nodo *aux;
	aux = cola->inicio;
	cola->inicio = aux->sig ; 
	aux->sig = NULL;
	if(cola->inicio == NULL) cola->fin = NULL;
	cola->cantidad--;
	void *dato = aux->dato;
	free(aux);
	return dato;
}

void enqueue_Nodo(Cola *cola,Nodo* nodo)
{	
	if(llenaC(*cola))return;//OVERFLOW
	if(vaciaC(*cola))
		cola->inicio = cola->fin = nodo;
	else
	{
		cola->fin->sig = nodo;
		cola->fin = nodo;
	}
	cola->cantidad++;	
}

Nodo* dequeue_Nodo(Cola *cola)
{	
	if(vaciaC(*cola)) return NULL; //UNDERFLOW
	Nodo *aux;
	aux = cola->inicio;
	cola->inicio = aux->sig ; 
	aux->sig = NULL;
	if(cola->inicio == NULL) cola->fin = NULL;
	cola->cantidad--;
	return aux;
}

void imprimirCola(Cola cola)
{
	for(int i = 0; i < cola.cantidad ; i++)
	{
		    if (i > 10) {
            break; 
       		}

		cola.imprimir( peekC(cola));
		printf(" ->");
		enqueue_Nodo( &cola , dequeue_Nodo(&cola));
	}		
}

void eliminarCola(Cola *cola)
{
	while (!vaciaC(*cola))
	{


		free(dequeue(cola));
	}

	
}


void* buscarC(Cola cola,void *dato,int (*comparar)(void*,void*))
{
	return NULL;
}

//Practica 
/*
Cola incializarCola(void)
{
    return (Cola) {NULL, NULL, -1, 0, NULL, NULL};
}

int llenaC(Cola cola)
{
	return cola.capacidad == cola.cantidad;
}

int vaciaC(Cola cola)
{
	return (cola.inicio == NULL && cola.cantidad == 0);
}

//añadir elementos

void enqueue(Cola *cola, void* dato)
{
	if(llenaC(*cola))
		return; //overflow amigo

		Nodo *nodo = crearNodo(dato);

		if(vaciaC(*cola)) //la cola esta vacia
			cola->inicio = nodo, cola->fin = nodo;
		else //la cola no esta vacia
			 cola->fin->sig = nodo, cola->fin= nodo;

		cola->cantidad++; //se incrementa la cantidad
}

void* peekC(Cola cola)
{
	if(vaciaC(cola))
		return NULL;
		return cola.inicio->dato; //devuelve el dato del primer nodo
}

void* dequeue(Cola *cola)
{
	if(vaciaC(*cola))
		return NULL; //No hay nada para sacar 
		
		Nodo* aux = cola->inicio; //guardamos el inicio
		cola->inicio = aux->sig;  //El inicio se actualiza al siguiente
		aux->sig = NULL;		  //aux es el inicio viejo y se desconecta del siguiente nodo
		if(cola->inicio == NULL) //si el nuevo inicio no hay nada 
			cola->fin = NULL;	 //se actualiza el fin y se pone NULL
		cola->cantidad--; 		 //se disminuye un articulo
		void *dato = aux->dato;  //se guarda el dato en un void dato
		free(aux);			     //free del nodo
		return dato;			 //returrn dato
}

void enqueue_Nodo(Cola *cola, Nodo* nodo)
{
	if(llenaC(*cola))
		return; //Overflow

		if(vaciaC(*cola))
			cola->inicio = nodo, cola->fin = nodo;
		else
			cola->fin->sig = nodo, cola->fin = nodo;
		
			cola->cantidad++; //se agrega cantidad
}

Nodo* dequeue_Nodo(Cola *cola)
{	
	if(vaciaC(*cola)) return NULL; //UNDERFLOW
	Nodo *aux;
	aux = cola->inicio;
	cola->inicio = aux->sig ; 
	aux->sig = NULL;
	if(cola->inicio == NULL) cola->fin = NULL;
	cola->cantidad--;
	return aux;
}


void imprimirCola(Cola cola)
{
	for(int i = 0; i < cola.cantidad ; i++)
	{
		cola.imprimir( peekC(cola));
		printf(" ->");
		enqueue_Nodo( &cola , dequeue_Nodo(&cola));
	}		
}


void imprimirCola(Cola cola)
{
	for(int i=0; i<cola.cantidad; i++)
	{
		cola.imprimir(peekC(cola))

	}
}

void* dequeue(Cola *cola)
{
	if(vaciaC(*cola))
		return NULL; 
		(*((int*)cola->inicio->dato))--;
}

void* escanear(Cola *cola) //Funcion para escanear y si mira que no hay articulos se borra el cliente
{
	if(vaciaC(*cola))
		return NULL; 
		int* articulos = (*((int*)cola->inicio->dato));
		articulos--;

		    if (articulos == 0){
				free(articulos);
        		free(dequeue(cola)); 
			}	
}



void escanearArticulo(Cola *cola)
{
    void *dato = peekC(*cola);      // obtener el dato del primer nodo
    if (dato == NULL) return;       // cola vacía

    int *articulos = (int*) dato;   // casteo a int*
    (*articulos)--;                 // restar un artículo

    if (*articulos == 0)            // si ya no tiene artículos
    {
        free(articulos);            // liberar memoria del entero
        dequeue(cola);              // eliminar nodo de la cola
    }
}

*/
