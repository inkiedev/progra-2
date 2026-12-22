//Carolina Sanchez 
//fecha: 15/12/2026
#include <stdio.h>
#include <stdlib.h>

//Ejercicio 1
/*
 * Ejercicio 1: Arbol binario de busqueda (ABB)
 * En un ABB, los valores menores van a la izquierda y los mayores
 * a la derecha. Si un valor ya esta en el arbol, no se inserta otra vez.
 */
typedef struct Nodo {
    int valor;
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

/* Crea un nodo nuevo sin hijos (ya esta hecha). */
Nodo *nuevoNodo(int valor) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));
    n->valor = valor;
    n->izq = NULL;
    n->der = NULL;
    return n;
}

/*
 * insertar (RECURSIVA, sin bucles): agrega valor al arbol y devuelve
 * la raiz del arbol resultante.
 * Caso base:      (escribe aqui cual es)
 * Caso recursivo: (escribe aqui cual es)
 */

Nodo *insertar(Nodo *raiz, int valor) {

    // Caso base: si el árbol está vacío
    if (raiz == NULL) {
        return nuevoNodo(valor);
    }

    // Si el valor es menor, va a la izquierda
    if (valor < raiz->valor) {
        raiz->izq = insertar(raiz->izq, valor);
    }

    // Si el valor es mayor, va a la derecha
    else if (valor > raiz->valor) {
        raiz->der = insertar(raiz->der, valor);
    }

    // Si es igual, no se inserta

    return raiz;
}

/*
 * altura (RECURSIVA, sin bucles): numero de niveles del arbol.
 * Un arbol vacio (NULL) tiene altura 0 y un solo nodo tiene altura 1.
 * Caso base:      Cuando la raiz es igual NULL
 * Caso recursivo: la izquiera va suma uno, sino tambien la derecha va sumando 1
 */

int altura(Nodo *raiz) {

    // Caso base
    if (raiz == NULL) {
        return 0;
    }

    // Caso recursivo
    int izquierda = altura(raiz->izq);
    int derecha = altura(raiz->der);

    if (izquierda > derecha) {
        return izquierda + 1;
    } else {
        return derecha + 1;
    }
}


/* ---------- No modificar lo de abajo ---------- */
void guardarInorden(Nodo *raiz, int arr[], int *n, int max) {
    if (raiz == NULL) return;
    guardarInorden(raiz->izq, arr, n, max);
    if (*n < max) arr[(*n)++] = raiz->valor;
    guardarInorden(raiz->der, arr, n, max);
}

void liberar(Nodo *raiz) {
    if (raiz == NULL) return;
    liberar(raiz->izq);
    liberar(raiz->der);
    free(raiz);
}

//-----------------------------------------
//Ejercicio 2

/*
 * Ejercicio 2: Camino con suma
 * Un camino va desde la raiz hasta una HOJA (un nodo sin hijos).
 * existeCamino devuelve 1 si algun camino suma exactamente objetivo,
 * y 0 si ninguno lo hace.
 */

/* Crea un nodo con sus dos hijos (ya esta hecha). */
Nodo *crear(int valor, Nodo *izq, Nodo *der) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));
    n->valor = valor;
    n->izq = izq;
    n->der = der;
    return n;
}

/*
 * existeCamino (RECURSIVA, sin bucles).
 * Caso base:      (escribe aqui cual es)
 * Caso recursivo: (escribe aqui cual es)
 */

int existeCamino(Nodo *raiz, int objetivo) {

    // Caso base: árbol vacío
    if (raiz == NULL) {
        return 0;
    }

    // Restamos el valor del nodo actual
    objetivo = objetivo - raiz->valor;

    // Si es una hoja, comprobamos si la suma coincide
    if (raiz->izq == NULL && raiz->der == NULL) {
        return objetivo == 0;
    }

    // Caso recursivo: buscar por izquierda o derecha
    return existeCamino(raiz->izq, objetivo) || existeCamino(raiz->der, objetivo);
}


/* Bonus (RECURSIVA): cuenta cuantas hojas tiene el arbol. */

int contarHojas(Nodo *raiz) {

    // Caso base: árbol vacío
    if (raiz == NULL) {
        return 0;
    }

    // Si no tiene hijos, es una hoja
    if (raiz->izq == NULL && raiz->der == NULL) {
        return 1;
    }

    // Caso recursivo: sumar las hojas
    return contarHojas(raiz->izq) +
           contarHojas(raiz->der);
}


/* ---------- No modificar lo de abajo ---------- */
void liberar2(Nodo *raiz) {
    if (raiz == NULL) return;
    liberar(raiz->izq);
    liberar(raiz->der);
    free(raiz);
}

void probar(Nodo *raiz, int objetivo, int esperado) {
    int obtenido = existeCamino(raiz, objetivo);
    printf("Suma %3d -> %d (esperado %d)  %s\n", objetivo, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}



int main(){
	int opcion;
	
	do{
		
			
		printf("---Menu---\n");
		printf("1. Arbol binario de busqueda.\n");
		printf("2. Camino con suma.\n");
		printf("3. Salir.\n");
		printf("Seleccione una opcion:");
		scanf("%d",&opcion);
		switch(opcion){
			
			case 1:{
					int claves[]  = {50, 30, 70, 20, 40, 60, 80, 35, 40};  /* el 40 se repite */
				    int esperado[] = {20, 30, 35, 40, 50, 60, 70, 80};
				    int recorrido[20];
				    int n = 0, i, ok, h;
				    Nodo *raiz = NULL;
				
				    for (i = 0; i < 9; i++)
				        raiz = insertar(raiz, claves[i]);
				
				    guardarInorden(raiz, recorrido, &n, 20);
				    ok = (n == 8);
				    for (i = 0; i < n && ok; i++)
				        if (recorrido[i] != esperado[i]) ok = 0;
				    printf("Inorden:");
				    for (i = 0; i < n; i++) printf(" %d", recorrido[i]);
				    printf("\n         (esperado 20 30 35 40 50 60 70 80)  %s\n", ok ? "OK" : "FALLO");
				
				    h = altura(raiz);
				    printf("Altura: %d (esperado 4)  %s\n", h, h == 4 ? "OK" : "FALLO");
				    h = altura(NULL);
				    printf("Altura del arbol vacio: %d (esperado 0)  %s\n", h, h == 0 ? "OK" : "FALLO");
				
				    liberar2(raiz);
				
				break;
			}
				
				break;
			case 2:{
					/*
				     *            5
				     *          /   \
				     *         4     8
				     *        /     / \
				     *      11     13   4
				     *     /  \          \
				     *    7    2          1
				     */
				    Nodo *raiz =
				        crear(5,
				              crear(4,
				                    crear(11, crear(7, NULL, NULL), crear(2, NULL, NULL)),
				                    NULL),
				              crear(8,
				                    crear(13, NULL, NULL),
				                    crear(4, NULL, crear(1, NULL, NULL))));
				    int hojas;
				
				    probar(raiz, 22, 1);
				    probar(raiz, 26, 1);
				    probar(raiz, 18, 1);
				    probar(raiz, 27, 1);
				    probar(raiz,  9, 0);   /* 5 + 4 = 9, pero ese 4 no es hoja */
				    probar(raiz, 30, 0);
				    probar(NULL,  0, 0);   /* un arbol vacio no tiene caminos */
				
				    hojas = contarHojas(raiz);
				    printf("Bonus, hojas: %d (esperado 4)  %s\n", hojas, hojas == 4 ? "OK" : "FALLO");
				
				    liberar(raiz);
				
				break;
			}
				
				break;
			case 3:
				printf("Saliendoo.\n");
				break;
			default:
				printf("Opcion no valida.\n");
				break;
		}
			
	}while(opcion!=3);

	
	return 0;
	
}