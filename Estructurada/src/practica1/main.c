#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../Estructuras/lista/lista.h"

// Definicion del Alumno
typedef struct {
    char nombre[64];
    unsigned int mat;
    int semestres;
    float promedio;
} Alumno;

// Prototipos de funciones
void* crearEntero(int dato);
int compararEnteros(void *a, void *b);
void imprimirEntero(void *a);
void* crearFlotante(float dato);
int compararFlotante(void *a, void *b);
void imprimirFlotante(void *a);

int compararPromedio(void *a, void* b);
int compararSemestres(void *a, void* b);
int compararMatricula(void *a, void* b);

void* crearAlumno(Alumno a);
int compararAlumnos(void *a, void *b);
void imprimirAlumno(void *a);

Alumno* RegistrarAlumno(Lista *lista);


void insertarEnPosicion(Lista *lista, void *dato, int pos);

int main(void)
{
    Lista lista;
    lista.inicio = NULL;
    lista.cant = 0;
    lista.imprimir = &imprimirAlumno;
    lista.comparar = &compararAlumnos;

    int opc=0;

    do{
        printf("\n--- Menu ---");
        printf("\n[1] Registrar Alumno");
        printf("\n[2] Desplegar Alumnos");
        printf("\n[3] Reordenar");
        printf("\n[4] Buscar Alumno");
        printf("\n[5] Borrar Alumno");
        printf("\n[6] Finalizar programa");
        printf("\nElige la opcion: ");
        scanf("%d", &opc);
        getchar(); 

        switch(opc){
        
		case 1:
			{
			Alumno* nuevo = RegistrarAlumno(&lista);
			 insertarOrdenado(&lista, nuevo);
			}
            break;

            case 2:
                mostrarLista(lista);
            break;

            case 3:
            {
                int opc;
                printf("\n---Reordenar---\n");
                printf("\n[1] Matricula");
                printf("\n[2] Nombre");
                printf("\n[3] Semestres");
                printf("\n[4] Promedio");
                printf("\nSelecciona una opcion: ");
                scanf("%d", &opc);
                getchar();

                switch(opc)
                {
                    case 1:

                        reordenar(&lista, &compararMatricula); //mando a llamar la funcion, mando la lista original, y mando a llamar
						//comparar matricula gracias al puntero a funcion, aja porque la lista es generica

                    break;
                    case 2:

                        reordenar(&lista, &compararAlumnos);

                    break;
                    case 3:

                        reordenar(&lista, &compararSemestres);

                    break;
                    case 4:

                        reordenar(&lista, &compararPromedio);

                    break;
                    default:

                        printf("\nOpcion invalida");
                        return 1;

                    break;
                }
                printf("\nLista reordenada");

            break;
            }
            break;

            case 4:
{
    int opcion;
    printf("\n--- Buscar Alumno ---\n");
    printf("[1] Matricula\n");
    printf("[2] Nombre\n");
    printf("[3] Semestres\n");
    printf("[4] Promedio\n");
    printf("Elige la opcion: ");
    scanf("%d", &opcion);
    getchar();

    void *buscado = NULL; 

    switch(opcion)
    {
        case 1: 
        {
            unsigned int mat;
            printf("Ingresa la matrícula: ");
            scanf("%u", &mat);
            getchar();
            Alumno aux;
            aux.mat = mat;
            buscado = crearAlumno(aux);
         
        }
        break;

        case 2: 
        {
            Alumno aux;
            printf("Ingresa el nombre: ");
            fgets(aux.nombre, 64, stdin)
			;
				int i=0;
				while(aux.nombre[i]!= '\0') {
					if (aux.nombre[i]== '\n') {
					aux.nombre[i]='\0';
					break;
        }
        i++;
    }

            buscado = crearAlumno(aux);
           
        }
        break;

        case 3: 
        {
            int sem;
            printf("Ingresa el semestre: ");
            scanf("%d", &sem);
            getchar();
            Alumno aux;
            aux.semestres = sem;
            buscado = crearAlumno(aux);   //el crear alumno regresa un void pointer y este se pasa a buscado o sea se guarda
           
        }
        break;

        case 4: 
        {
            float prom;
            printf("Ingresa el promedio: ");
            scanf("%f", &prom);
            getchar();
            Alumno aux;
            aux.promedio = prom;
            buscado = crearAlumno(aux);
           
        }
        break;

        default:
            printf("Opcion no valida\n");
            break;
    }


    if (buscado!= NULL) //si es igual a nulo pues el void pointer no se devolvio
    {
        void *resultado = buscarDato(lista, buscado);   //parametros lista y el valor a buscar xd
        if(resultado!= NULL)  //si el void pointer es null o sea no se encontro el alumno
            imprimirAlumno(resultado);  //se imprime
        else
            printf("El alumno no se encontro nimodo\n");  //pos no se encontre
        free(buscado); //free a nuestra copia
    }
}
break;
            case 5:
			{
               
				unsigned int mat;
				printf("Ingresa la matricula del alumno a eliminar: ");
				scanf("%u", &mat);
				getchar(); 

				Alumno aux;  //Se crea una copia 
				aux.mat = mat;  //en la copia solo se pone la matricula
				void *aBorrar= crearAlumno(aux);    //crear alumno regresa el resultado  aborrar
				lista.comparar= compararMatricula; //esto se hace por que comparar matricula regresa un entero

				borrarDato(&lista, aBorrar);       
				free(aBorrar);                  
			}
            break;

            case 6:
                printf("Bye\n");
            break;

            default:
                printf("\nOpcion incorrecta\n");
            break;
        }

    } while(opc != 6);

    return 0;
}

void* crearEntero(int dato)
{
    int *nuevo = malloc(sizeof(int));
    *nuevo = dato;
    return nuevo;
}

int compararEnteros(void *a, void *b)
{
    int *ea = a, *eb = b;
    if(*ea < *eb) return -1;
    else if(*ea > *eb) return 1;
    else return 0;
}

void imprimirEntero(void *a)
{
    int *ea = a;
    printf("%d", *ea);
}

void* crearFlotante(float dato)
{
    float *nuevo = malloc(sizeof(float));
    *nuevo = dato;
    return nuevo;
}

int compararFlotante(void *a, void *b)
{
    float *ea = a, *eb = b;
    if(*ea < *eb) return -1;
    else if(*ea > *eb) return 1;
    else return 0;
}

int compararPromedio(void *a, void *b)
{
    Alumno *ea = a, *eb = b;
    if(ea->promedio < eb->promedio) return -1;
    else if(ea->promedio > eb->promedio) return 1;
    else return 0;
}

int compararMatricula(void *a, void *b)
{
	Alumno *ea = a, *eb = b;
    if(ea->mat < eb->mat) return -1;
    else if(ea->mat > eb->mat) return 1;
    else return 0;
}

int compararSemestres(void *a, void *b)
{
	Alumno *ea = a, *eb = b;
    if(ea->semestres < eb->semestres) return -1;
    else if(ea->semestres > eb->semestres) return 1;
    else return 0;
}

void imprimirFlotante(void *a)
{
    float *ea = a;
    printf("%.2f", *ea);
}

void* crearAlumno(Alumno a)
{
    Alumno *nuevo = malloc(sizeof(Alumno));
    *nuevo = a;
    return nuevo;
}

int compararAlumnos(void *a, void *b)
{
    Alumno *aa = a, *ab = b;
    return strcmp(aa->nombre, ab->nombre);
}


void imprimirAlumno(void *a)
{
    Alumno *aa = a;
    printf("Nombre:%s Matricula:%u Semestre:%d Promedio:%.2f\n", aa->nombre, aa->mat, aa->semestres, aa->promedio);
}

Alumno* RegistrarAlumno(Lista *lista)
{
	Alumno* nuevo=malloc(sizeof(Alumno));

	printf("\nIngresa el nombre del alumno: ");
	fgets(nuevo->nombre, 64, stdin);
	int i=0;
		while(nuevo->nombre[i]!='\0') {
    if (nuevo->nombre[i]=='\n')
		{
        nuevo->nombre[i]='\0';
        break;
    }
    i++;
}
	
	printf("\nEn que semestre se encuentra el alumno: ");
	scanf("%d", &nuevo->semestres);

    int matricula;
    do {
        matricula = 0;
        printf("\nIngresa la matricula: ");
        scanf("%u", &nuevo->mat);
        while(getchar() != '\n'){
            
        }

		Nodo *actual;
        for(actual = lista->inicio; actual != NULL; actual = actual->sig)
        {
            Alumno *Alumnoa = (Alumno*)actual->dato;
            if(Alumnoa->mat == nuevo->mat)
            {
                printf("La matricula ya existe, ingresa otra\n");
                matricula = 1;
                break;
            }
        }
    } while(matricula);

	printf("\nQue promedio tiene el alumno: ");
	scanf("%f", &nuevo->promedio);
	
	
	getchar();
	return nuevo;

}