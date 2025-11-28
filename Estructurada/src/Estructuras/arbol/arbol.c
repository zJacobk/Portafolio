#include "arbol.h"

void insertarArbolOrdenado(NodoA *raiz,void *dato,int (*comparar)(void*,void*))
{
	if(comparar(dato,raiz->dato)<=0) //Si es izquierda
	{
		//IZQUIERDA
		if(raiz->izq) //si hay un nodo ya hecho
			insertarArbolOrdenado(raiz->izq,dato,comparar);
		else
			raiz->izq = crearNodoA(dato); //si no hay nada crea
	}
	else
	{
		//DERECHA
		if(raiz->dch) //verifica si hay un nodo ya hecho
			insertarArbolOrdenado(raiz->dch,dato,comparar); //si hay un nodo ya hecho, se hace recursividad
		else
			raiz->dch = crearNodoA(dato); //si esta vacio el nodo o sea null se crea el nuevo nodo
	}
}


void insertarArbol(Arbol *arbol,void *dato) //este metodo es para trabajar con raiz original
{
	if(!arbol->raiz) //si no hay raiz crea un dato
		arbol->raiz = crearNodoA(dato); //el dato se pone en raiz
	else  //si si lo hay entonces el dato se pasa a insertar ordenado
		insertarArbolOrdenado(arbol->raiz,dato,arbol->comparar);
	arbol->cantidad++;
}

void imprimir_arbol(NodoA* nodo, int nivel,void (*imprimir)(void*))
{
    int i;
    if (nodo != NULL)
        {
        printf(" ");
		imprimir(nodo->dato);
        if(nodo->dch)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____R ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->dch, nivel + 1,imprimir);
        }
        if(nodo->izq)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                printf(" |      ");
                //printf(" |      ");
            }
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____L ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->izq, nivel + 1,imprimir);
        }
    }
}

void imprimirArbol(Arbol arbol)
{
	imprimir_arbol(arbol.raiz,0,arbol.imprimir);
}

void preorden(NodoA *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	printf(" ");
	imprimir(raiz->dato);
	preorden(raiz->izq,imprimir);
	preorden(raiz->dch,imprimir);
}

void orden(NodoA *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	orden(raiz->izq,imprimir);
	printf(" ");
	imprimir(raiz->dato);
	orden(raiz->dch,imprimir);	
}

void inverso(NodoA *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	inverso(raiz->dch,imprimir);	
	printf(" ");
	imprimir(raiz->dato);
	inverso(raiz->izq,imprimir);
}

void postorden(NodoA *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	postorden(raiz->izq,imprimir);
	postorden(raiz->dch,imprimir);
	printf(" ");
	imprimir(raiz->dato);	
}


void imprimirOrden(Arbol arbol,int opcion)
{
	switch(opcion)
	{
		case PREORDEN: 
			preorden(arbol.raiz,arbol.imprimir);
			break;
		case ORDEN: 
			orden(arbol.raiz,arbol.imprimir);
			break;
		case INVERSO: 
			break;
		case POSTORDEN: 
			postorden(arbol.raiz,arbol.imprimir);
			break;
	}
}

//-------------------------------------------------------------------------------------------------
void calcularAltura(NodoA *raiz,int *altura)
{
	int izquierdo,derecho;
	izquierdo = derecho = *altura; //pone en 1 izquierda y derecha
	if(raiz->izq && izquierdo++ ) //si hay hijo izquierda aumenta izquierdo++
		calcularAltura(raiz->izq,&izquierdo); //hace recursividad hasta ir hasta lo mas bajo de 
	if(raiz->dch && derecho++ )
		calcularAltura(raiz->dch,&derecho); 
	*altura = (izquierdo>derecho) ? izquierdo:derecho; 
}

int altura(Arbol arbol)
{
	if(!arbol.raiz) //Si el arbol no tiene raiz devuelve altura 0
		return 0;
	int altura = 1; //si si lo tiene incializa en 1
	calcularAltura(arbol.raiz,&altura);  //llamada a funcion calcular altura
	return altura;  //retorna altura
}
//---------------------------------------------------------------
void eliminarNodos(NodoA *raiz, void (*liberar)(void*)) {
    if (!raiz)
        return;

    eliminarNodos(raiz->izq, liberar);
    eliminarNodos(raiz->dch, liberar);

    if (liberar) //Aqui se liberar Pero es el ultimo paso para poder hacer recursion
        liberar(raiz->dato); //primero el dato

    free(raiz); //luego al final la raiz
}

void eliminarArbol(Arbol *arbol) {
    if (!arbol->raiz)
        return;

    eliminarNodos(arbol->raiz, arbol->liberar);
    arbol->raiz = NULL;
    arbol->cantidad = 0;
}
//-------------------------------------------------------------------------------------
void extraccionDatos(NodoA *raiz,void **datos,int *indice)
{
	if(!raiz)  
		return;
	extraccionDatos(raiz->izq,datos,indice);
	datos[*indice] = raiz->dato;
	(*indice)++;
	extraccionDatos(raiz->dch,datos,indice);
}



void equilibrar(Arbol *arbol)
{
	void (*liberar)(void*) = arbol->liberar;
	arbol->liberar = NULL;
	int indice = 0; //variable para la llamada de la funcion extraccion datos
	int cantidad = arbol->cantidad; //se guarda la cantidad
	int *indices = calloc(cantidad,sizeof(int)); //arreglo int dinamico
	//----- Arreglo de datos ----------------------
	void **datos = calloc(cantidad,sizeof(void*));
	extraccionDatos(arbol->raiz,datos,&indice);
	//---------------------------------------------

	//---- Arreglo de indices ---------------------
	for(int i = 0; i<cantidad; i++){
		indices[i] = i;  
	}

	//---- Vaciar arbol -----------------------------
	eliminarArbol(arbol);
	//ARBOL VACIO
	//DATOS EN EL ARREGLO
	//HACER INSERCIONES EN EL ARBOL PARA QUE 
	//QUEDE EQUILIBRADOS
	//SACAR INDICES Y COLOCARLOS EN EL ARREGLO DSE INDICES

	insercionBalanceada(arbol, datos, 0, cantidad - 1);
	
	arbol->liberar = liberar;
	free(datos);
	free(indices);
}

void insercionBalanceada(Arbol *arbol, void **datos, int inicio, int fin)
{
    if (inicio > fin) {
        return;
    }

    int medio = inicio + (fin - inicio) / 2;
    insertarArbol(arbol, datos[medio]);

    insercionBalanceada(arbol, datos, inicio, medio - 1); 
    insercionBalanceada(arbol, datos, medio + 1, fin);
}


int datosIguales(Arbol* arbolA, Arbol* arbolB){
    if(arbolA->raiz == NULL && arbolB->raiz == NULL)
        return 1;
    if(arbolA->cantidad != arbolB->cantidad)
        return 0;

    int cantidad = arbolA->cantidad;
    void **datos = calloc(cantidad, sizeof(void*));
    int indice = 0;
    extraccionDatos(arbolA->raiz, datos, &indice);

    void **datos2 = calloc(cantidad, sizeof(void*));
    int indice2 = 0;
    extraccionDatos(arbolB->raiz, datos2, &indice2);
	int bandera = 1;

    for(int i = 0; i < cantidad; i++){
        if (*(int*)datos2[i] != *(int*)datos[i]){
            bandera = 0;
        }
    }

    free(datos);
    free(datos2);
    return bandera;
}

int estructuraIgual(NodoA *raizA, NodoA *raizB) {
    if (raizA == NULL && raizB == NULL) //El subarbol es igual O no hay nada que es igual
        return 1;

    if (raizA == NULL || raizB == NULL) //Caso no es igual
        return 0;

    int izquierdoIgual = estructuraIgual(raizA->izq, raizB->izq);
    int derechoIgual  = estructuraIgual(raizA->dch, raizB->dch);
    if (izquierdoIgual && derechoIgual)
        return 1;
    else
        return 0;
}

void eliminarDato(Arbol *arbol){
    if(!arbol->raiz){
        printf("El arbol esta vacio\n");
        return;
    }
    
    int numero;
    printf("Que dato del arbol quieres eliminar: ");
    scanf("%d", &numero);

    int cantidad = arbol->cantidad;
   
    void **datos = calloc(cantidad, sizeof(void*));
    int indice = 0;

    void **datosFiltrados = calloc(cantidad, sizeof(void*)); 
	int nuevaCantidad = 0;
    extraccionDatos(arbol->raiz, datos, &indice); 

    for(int i = 0; i<cantidad; i++){
        if(*(int*)datos[i] != numero){ 
            datosFiltrados[nuevaCantidad++] = datos[i]; 
        }else{
            arbol->liberar(datos[i]);
        }
    }  

    void (*liberar_copia)(void*) = arbol->liberar; //copia
    arbol->liberar = NULL; //desactivamos temporalmente
    eliminarArbol(arbol);
    arbol->liberar = liberar_copia;
 
    for(int i = 0; i<nuevaCantidad; i++){
        insertarArbol(arbol, datosFiltrados[i]);
    }

    free(datos);
    free(datosFiltrados);
}














