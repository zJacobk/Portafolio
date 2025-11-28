#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <stdarg.h>
#include <time.h>
#include "../captura/captura.h"
#include "../Estructuras/arbol/arbol.h"


int* crearEntero(int);
int compararEntero(void*,void*);
void imprimirEntero(void*);
void liberarDato(void *dato);


int main(void)
{
    Arbol arbolA;
    arbolA.raiz = NULL;
    arbolA.liberar = &liberarDato;
    arbolA.cantidad = 0;
    arbolA.imprimir = &imprimirEntero;
    arbolA.comparar = &compararEntero;

    Arbol arbolB;
    arbolB.raiz = NULL;
    arbolB.liberar = &liberarDato;
    arbolB.cantidad = 0;
    arbolB.imprimir = &imprimirEntero;
    arbolB.comparar = &compararEntero;

    int opc;
    int dato;
    do{
        printf("\n--- Menu ---\n");
        printf("[1] Insetar dato en arbol A\n");
        printf("[2] Insetar dato en arbol B\n");
        printf("[3] Comparar arbol\n");
        printf("[4] eliminar dato en arbol A\n");
        printf("[5] eliminar dato en arbol B\n");
        printf("[6] profundidades\n");
        printf("[7] Equilibrar arboles\n");
        printf("[8] Mostrar arboles\n");
        printf("[9] Terminar programa\n");
        printf(" Elige la opcion: ");
        scanf("%d", &opc);

        switch(opc){
            case 1:
            {
                printf("Que numero quieres ingresar al Arbol A: ");
                inputEntero("Porfavor ingresa el numero a ingresar: ", &dato);
                insertarArbol(&arbolA, crearEntero(dato));
            }
                break;
            case 2:
            {
                printf("Que numero quieres ingresar al Arbol B: ");
                inputEntero("Porfavor ingresa el numero a ingresar: ", &dato);
                insertarArbol(&arbolB, crearEntero(dato));
            }
                break;
            case 3:
            {
                int y;
                printf("Comparacion de arboles\n");
                y = datosIguales(&arbolA, &arbolB);
                int estructura = estructuraIgual(arbolA.raiz, arbolB.raiz);
                if(y == 1 && estructura == 1){
                    printf("Los arboles tienen los datos iguales y sus estructuras\n");
                } else if(y == 1 ){
                    printf("Los datos son iguales\n");
                } else if( estructura ==1){
					printf("La estructura es igual\n");
				} else{
					printf("Nada es igual\n");
				}
            }
                break;
            case 4:
                eliminarDato(&arbolA);
                break;
            case 5:
                eliminarDato(&arbolB);
                break;
            case 6:
            {
                int opcAlt, alturaA, alturaB;

                printf("De que arbol quieres la altura?: \n");
                printf("[1] Arbol A\n");
                printf("[2] Arbol B\n");
                printf("Selecciona la opcion: ");
                scanf("%d", &opcAlt);

                switch(opcAlt){
                    case 1:
                        alturaA = altura(arbolA);
                        printf("La altura del arbol A es: [%d]\n", alturaA);
                        break;
                    case 2:
                        alturaB = altura(arbolB);
                        printf("La altura del arbol B es: [%d]\n", alturaB);
                        break;
                    default:
                        printf("Tas mal\n");
                        break;
                }
            }
                break;
            case 7:
            {
                int j;
                printf("Que arbol quieres equilibrar?\n");
                printf("[1] arbol A\n");
                printf("[2] arbol B\n");
                printf("Elige la opcion: \n");
                scanf("%d", &j);

                if(j == 1){
                    equilibrar(&arbolA);
                }else if( j == 2){
                    equilibrar(&arbolB);
                }else{
                    printf("Opcion incorrecta\n");
                }
            }
                break;
            case 8:
            {
                int impresion;
                printf("Que arbol quieres imprimir: \n");
                printf("[1] arbol A\n");
                printf("[2] arbol B\n");
                printf("Elige la opcion: ");
                scanf("%d", &impresion);

                int opcion;

                if (impresion==1 || impresion==2) {
                    printf("Como quieres imprimir tu arbol: \n");
                    printf("[1] PREORDEN\n");
                    printf("[2] ORDEN\n");
                    printf("[3] INVERSO\n");
                    printf("[4] POSTORDEN\n");
                    printf("[5] Visual\n");
                    printf("Elige la opcion: ");
                    scanf("%d", &opcion);

                    Arbol arbolActual = (impresion == 1) ? arbolA : arbolB;

                    if (opcion == 5) {
                        imprimirArbol(arbolActual);
                    } else if (opcion >= 1 && opcion <= 4) {
                        imprimirOrden(arbolActual, opcion);
                    } else {
                        printf("Opcion incorrecta\n");
                    }

                } else {
                    printf("Opcion invalida\n\n");
                }
                break;
            }
            case 9:
                printf("Tas mal\n\n");
                break;
            default:
                printf("Opcion incorrecta\n");
                break;
        }
    }while(opc!=9);
    return 0;
}

int* crearEntero(int dato)
{
    int *nuevo = malloc(sizeof(int));
    *nuevo = dato;
    return nuevo;
}

void liberarDato(void *dato) {
    free(dato); 
}

int compararEntero(void*a,void*b)
{
    int *aa = a,*bb=b;
    if(*aa==*bb)return 0;
    else if(*aa<*bb)return -1;
    else return 1;
}

void imprimirEntero(void *a)
{
    int *aa=a;
    printf("%d ",*aa);
}
