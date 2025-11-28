#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include "../captura/captura.h"
#include "../Estructuras/heap/heap.h"
#include "../Estructuras/arbol/arbol.h"

typedef struct {
    char *nombre;
    int num;  
} Archivo;

void agregarArchivo(Heap* heap);
void imprimirArchivo(void *a);
int compararArchivo(void*a,void*b);
void eliminarArchivoEspecifico(Heap *heap);
void procesarArchivo(Heap *heap);
void mostrarPrimeros5(Heap *heap);


int main(void)
{
    Heap heap = inicializarHeap(&imprimirArchivo, &compararArchivo);


    int opc;
    do {
        printf("\n\n");
        mostrarPrimeros5(&heap);
        printf("\n[1] CAMBIAR PRIORIDAD\n");
        printf("[2] MOSTRAR COLA DE IMPRESIÓN\n");
        printf("[3] AGREGAR ARCHIVO\n");
        printf("[4] PROCESAR/IMPRIMIR ARCHIVO\n");
        printf("[5] ELIMINAR ARCHIVO\n");
        printf("[6] ELIMINAR TODOS LOS ARCHIVOS\n");
        printf("[7] Salir\n");
        inputEntero("Dame la opcion: ", &opc);

        switch (opc) {
			case 1:
                heap.tipo = (heap.tipo == MIN) ? MAX : MIN;
                heapify(&heap);
                printf("Prioridad cambiada");
                imprimirHeap(heap);
                imprimirArbol(heap.arbol);
                break;

            case 2:
			if(heap.cantidad == 0){
				printf("\nNo hay nada, porfavor ingresa un archivo\n");
			}
				printf("\n");
				imprimirHeap(heap);
				printf("\n");
                imprimirArbol(heap.arbol); 
                break;

            case 3: 
			{
				agregarArchivo(&heap);
                imprimirHeap(heap);
                imprimirArbol(heap.arbol);
            }
				break;
            case 4:
			{
				procesarArchivo(&heap);
                imprimirHeap(heap);
                imprimirArbol(heap.arbol);
            }
				break;
            case 5:
				eliminarArchivoEspecifico(&heap);
                imprimirHeap(heap);
                imprimirArbol(heap.arbol);
                break;
            case 6: 
			{
				for(int i = 0; i < heap.cantidad; i++){
                	quitarHeap(&heap);
				}
                imprimirHeap(heap);
                imprimirArbol(heap.arbol);
			}
                break;

            case 7: 
                break;

            default:
                printf("Opcion invalida\n");
        }
    } while (opc != 7);

    return 0;
}

void imprimirArchivo(void *a) {
    Archivo *archivo = (Archivo*)a;
    printf("Archivo: %s, Paginas: %d\n", archivo->nombre, archivo->num);
}

int compararArchivo(void *a, void *b) {
    Archivo *aa = (Archivo*)a;
    Archivo *bb = (Archivo*)b;
    if (aa->num == bb->num) return 0;
    return (aa->num < bb->num) ? -1 : 1;
}


void agregarArchivo(Heap* heap) {
    Archivo* nuevoArchivo = (Archivo*)calloc(1,sizeof(Archivo));
    if(!nuevoArchivo) return;
    inputCadenaDinamica("Nombre del archivo: ", &(nuevoArchivo->nombre), 100);
    int num;
    inputEntero("Numero de paginas: ", &num);
    nuevoArchivo->num = num;
    insertarHeap(heap, nuevoArchivo);
}

void eliminarArchivoEspecifico(Heap *heap) {
    if (heap->cantidad == 0) {
        printf("\nNo hay archivos\n");
        return;
    }

    printf("\nArchivos\n");
    for (int i = 0; i < heap->cantidad; i++) {
        Archivo *arch = (Archivo*)heap->arr[i]->dato;
        printf("[%d] %s (%d paginas)\n", i + 1, arch->nombre, arch->num);
    }

    int indice;
    inputEntero("Selecciona el indice del archivo a eliminar: ", &indice);
    indice--; 

    if (indice < 0 || indice >= heap->cantidad) {
        printf("Índice fuera de rango\n");
        return;
    }


    Archivo *arch = (Archivo*)heap->arr[indice]->dato;
    free(arch->nombre);
    free(arch);
    free(heap->arr[indice]);

    heap->arr[indice] = heap->arr[heap->cantidad - 1];
    heap->cantidad--;

    if (heap->cantidad > 0) {
        heap->arr = realloc(heap->arr, sizeof(NodoA*) * heap->cantidad);
        heapify(heap);
    } else {
        free(heap->arr);
        heap->arr = NULL;
    }

    printf("Archivo finished\n");
}


void procesarArchivo(Heap *heap){
	if(heap->cantidad == 0){
		return;
	}

	Archivo *archivo = (Archivo*)quitarHeap(heap);
    if(archivo) {
        printf("\nArchivo procesado");
		free(archivo->nombre);
		free(archivo);
    }
}

void mostrarPrimeros5(Heap *heap){
    printf("\n--- Primeros 5 archivos en la cola ---\n");
    int limite = (heap->cantidad < 5) ? heap->cantidad : 5;
    for(int i = 0; i < limite; i++){
        Archivo *arch = (Archivo*)heap->arr[i]->dato;
        printf("[%d] %s (%d paginas)\n", i+1, arch->nombre, arch->num);
    }
    printf("\n\n");
}