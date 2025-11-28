#include "pila.h"
#include "../nodos/nodo.h"
#include "../../captura/captura.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int llena(Pila pila)
{
    return pila.cantidad == pila.capacidad;
}
int vacia(Pila pila)
{
    return pila.cantidad == 0 && pila.cima==NULL ;
}

void push(Pila *pila,void *dato)
{
    if(llena(*pila))
    {
        printf("\n Overflow");
    }
    else
    {
        Nodo *nuevo = crearNodo(dato);
        nuevo->sig = pila->cima;
        pila->cima = nuevo;
        pila->cantidad++;
    }
}
void* pop(Pila *pila)
{
    if(vacia(*pila))
    {
        printf("\n Underflow");
        return NULL;
    }
    else
    {
        Nodo *aux = pila->cima;      
        pila->cima = aux->sig;
        aux->sig = NULL;
        void *dato = aux->dato;
        free(aux);
        pila->cantidad--;
        return dato;
    }
}

void push_nodo(Pila *pila,Nodo *nuevo)
{
    if(llena(*pila))
    {
        printf("\n Overflow");
    }
    else
    {
        nuevo->sig = pila->cima;
        pila->cima = nuevo;
        pila->cantidad++;
    }
}

Nodo* pop_nodo(Pila *pila)
{
    if(vacia(*pila))
    {
        printf("\n Underflow");
        return NULL;
    }
    else
    {
        Nodo *aux = pila->cima;      
        pila->cima = aux->sig;
        aux->sig = NULL;
        pila->cantidad--;
        return aux;
    }
}

void imprimirPila(Pila pila)
{
    Pila aux = (Pila){NULL,pila.capacidad,0,NULL};
    Nodo *nodo;
    printf("\n\nPila [%d]:",pila.cantidad);
    while( !vacia(pila) )
    {
        nodo = pop_nodo(&pila);
        printf("\n ");
        pila.imprimir(nodo->dato);
        push_nodo(&aux,nodo);
    }
    while( !vacia(aux) )
        push_nodo(&pila,pop_nodo(&aux));
}
void imprimirPilaInvertida(Pila pila)
{
    Pila aux = (Pila){NULL,pila.capacidad,0,NULL};
    Nodo *nodo;
    printf("\n\nPila Invertida [%d]:",pila.cantidad);
    while( !vacia(pila) )
        push_nodo(&aux,pop_nodo(&pila));
    while( !vacia(aux) )
    {        
        nodo = pop_nodo(&aux);
        printf("\n ");
        pila.imprimir(nodo->dato);
        push_nodo(&pila,nodo);
    }    
}

void eliminarPila(Pila *pila)
{
    void *dato;
    while(!vacia(*pila))
    {
        dato = pop(pila);
        if( pila->liberar )
            pila->liberar(dato);
    }
}

void inicializarPila(Pila *pila)
{
    pila->cima = NULL;
    pila->capacidad = -1;
    pila->cantidad = 0;
    pila->imprimir = NULL;
    pila->liberar = NULL;
}

void* peek_nodo(Pila pila)
{
    if (vacia(pila)) {
        return NULL;
    }
    return pila.cima->dato; 
}


int PrimerEjercicio(Pila *pila)
{
    int x;
    char mensaje[50];
    int bandera = 1;

    printf("\nVerificacion de palindromo\n");
    x = inputCadena("Ingresa tu palindromo: ", mensaje, 50);

    if(x != 0)
    {
        int i = 0;
        while(mensaje[i] != '\0')
        {
            
            char* caracter = malloc(sizeof(char));
            if(caracter) {
                *caracter = mensaje[i];
                Nodo* nuevo = crearNodo(caracter);
                push_nodo(pila, nuevo);
            }
            i++;
        }

        int j = 0;
        
        while(pila->cantidad != 0)
        {
            Nodo* nuevo = pop_nodo(pila);
            char letra = *((char*)nuevo->dato);
            if(letra != mensaje[j])
            {
                bandera = 0;
            }
            free(nuevo->dato);
            free(nuevo);
            j++;
        }


    }

    return bandera;
}

void SegundoEjercicio(Pila *pila)
{
    int bandera = 1;
    char mensaje[50];
    int x = inputCadena("Ingresa tu mensaje: ", mensaje, 50);

    if(x != 0)
    {
        int i = 0;
        while(mensaje[i] != '\0' && bandera == 1) 
        {
            if(mensaje[i] == '(' || mensaje[i] == '{' || mensaje[i] == '[')
            {  
                char* caracter = malloc(sizeof(char));
                if(caracter) {
                    *caracter = mensaje[i];
                    push(pila, caracter); 
                }
            }
            else if(mensaje[i] == ')' || mensaje[i] == '}' || mensaje[i] == ']')
            {
                if(vacia(*pila))
                {
                    bandera = 0; 
                }
                else
                {
                    char* caracter_pila = (char*)pop(pila);
                    char apertura = *caracter_pila;
                    free(caracter_pila);

                    if( (mensaje[i] == ')' && apertura != '(') ||
                        (mensaje[i] == '}' && apertura != '{') ||
                        (mensaje[i] == ']' && apertura != '[') )
                    {
                        bandera = 0; 
                    }
                }
            }
            i++;
        }

        if(bandera == 1 && !vacia(*pila))
        {
            bandera = 0; 
        }

        eliminarPila(pila);

        if(bandera == 1)
            printf("\nLa verificacion de parentesis es correcta\n");
        else
            printf("\nLa verificacion de parentesis es incorrecta\n");
    }
}

void tercerEjercicio(Pila *pila)
{
    char salida[100];
    char mensaje[50];
    int pos = 0;
    
    int x = inputCadena("Que ecuacion quieres ingresar: ", mensaje, 50);
    
    if(x == 0)
    {
        printf("Error al leer la expresion\n");
        return;
    }

    int i = 0;
    while(mensaje[i] != '\0')
    {
        char a = mensaje[i];
        
        if(a == ' ')
        {
            i++;
            continue;
        }

        if((a >= 'A' && a <= 'Z') || (a >= 'a' && a <= 'z') || (a >= '0' && a <= '9'))
        {
            salida[pos++] = a;
        }
 
        else if(a == '(')
        {
            char* caracter = malloc(sizeof(char));
            *caracter = a;
            push(pila, caracter);
        }

        else if(a == '+' || a == '-' || a == '*' || a == '/' || a == '^')
        {
            while(!vacia(*pila))
            {
                char* top = (char*)peek_nodo(*pila);
                
                if(*top == '(')
                    break;

                if(a == '^' && prioridad(a) > prioridad(*top))
                    break;
                else if(a != '^' && prioridad(a) >= prioridad(*top))
                    break;
                
                char* op = (char*)pop(pila);
                salida[pos++] = *op;
                free(op);
            }
            
            char* caracter = malloc(sizeof(char));
            *caracter = a;
            push(pila, caracter);
        }

        else if(a == ')')
        {
            int encontrado = 0;
            while(!vacia(*pila))
            {
                char* top = (char*)peek_nodo(*pila);
                if(*top == '(')
                {
                    char* op = (char*)pop(pila);
                    free(op);
                    encontrado = 1;
                    break;
                }
                char* op = (char*)pop(pila);
                salida[pos++] = *op;
                free(op);
            }
            
            if(!encontrado)
            {
                printf("Error: Parentesis desbalanceados\n");
                eliminarPila(pila);
                return;
            }
        }
        i++;
    }

    while(!vacia(*pila))
    {
        char* top = (char*)peek_nodo(*pila);
        if(*top == '(')
        {
            printf("Error: Parentesis desbalanceados\n");
            eliminarPila(pila);
            return;
        }
        
        char* op = (char*)pop(pila);
        salida[pos++] = *op;
        free(op);
    }

    salida[pos] = '\0';
    printf("\nExpresion postfija: %s\n", salida);
}

int prioridad(char op) {

    int valor = 0;

    switch (op) 
    {
        case '^': //Este el de potencia 
            valor = 3;
        break;

        case '*': //Multiplicacion
            valor = 2;
        break;

        case '/': //Division
            valor = 2;
        break;

        case '+': //Suma
            valor = 1;
        break;

        case '-': //Resta
            valor = 1;
        break;

        default:
            valor = 0;
        break;
    }

    return valor; 
}



























