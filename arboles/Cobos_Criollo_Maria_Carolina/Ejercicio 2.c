//Nombre: Maria Carolina Cobos
#include <stdio.h>
#include <stdlib.h>

//Estructura general del arbol
typedef struct Nodo {
    int valor;
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;


/*
 * Ejercicio 1: Arbol binario de busqueda (ABB)
 * En un ABB, los valores menores van a la izquierda y los mayores
 * a la derecha. Si un valor ya esta en el arbol, no se inserta otra vez.
 */

/* Crea un nodo nuevo sin hijos */
Nodo *nuevoNodo(int valor) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));

    if (n == NULL) {
        printf("Error al reservar memoria.\n");
        exit(1);
    }
	
    n->valor = valor;
    n->izq = NULL;
    n->der = NULL;
	
    return n;
}

/*
 * insertar (RECURSIVA, sin bucles): agrega valor al arbol 
 y devuelve la raiz del arbol resultante
 
 * Caso base:
 Cuando la raiz es NULL, se crea un nuevo nodo.
 
 * Caso recursivo:
 Si el valor es menor, se inserta a la izquierda.
 Si es mayor, se inserta a la derecha.
 Si es igual, no se inserta nuevamente.
 */

Nodo *insertar(Nodo *raiz, int valor) {
	
    if (raiz == NULL) {
        return nuevoNodo(valor);
    }
	
    if (valor < raiz->valor) {
        raiz->izq = insertar(raiz->izq, valor);
    }
    else if (valor > raiz->valor) {
        raiz->der = insertar(raiz->der, valor);
    }
	
    return raiz;
}

/*
* altura (RECURSIVA, sin bucles): numero de niveles del arbol.
 Un arbol vacio (NULL) tiene altura 0 y un solo nodo tiene altura 1.
* Caso base:
Si la raiz es NULL, la altura es 0.

* Caso recursivo:
Se calcula la altura izquierda y derecha.
Se devuelve la mayor mas uno.
*/

int altura(Nodo *raiz) {
	
    if (raiz == NULL) {
        return 0;
    }
	
    int izquierda = altura(raiz->izq);
    int derecha = altura(raiz->der);
	
    if (izquierda > derecha) {
        return izquierda + 1;
    }
    else {
        return derecha + 1;
    }
}

/* Recorrido inorden */
void guardarInorden(Nodo *raiz, int arr[], int *n, int max) {
	
    if (raiz == NULL) return;
	
    guardarInorden(raiz->izq, arr, n, max);
	
    if (*n < max) {
        arr[(*n)++] = raiz->valor;
    }
	
    guardarInorden(raiz->der, arr, n, max);
}


/*
Ejercicio 2: Camino con suma
Un camino va desde la raiz hasta una HOJA (un nodo sin hijos).
existeCamino devuelve 1 si algun camino suma exactamente objetivo,
y 0 si ninguno lo hace.
*/

/* Crea un nodo con sus dos hijos */

Nodo *crear(int valor, Nodo *izq, Nodo *der) {
	
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));
	
    if (n == NULL) {
        printf("Error al reservar memoria.\n");
        exit(1);
    }
	
    n->valor = valor;
    n->izq = izq;
    n->der = der;
	
    return n;
}

/*
* existeCamino (RECURSIVA, sin bucles).
 
* Caso base:
Si la raiz es NULL, devuelve 0.

* Caso recursivo:
Se resta el valor del nodo al objetivo.
Si llegamos a una hoja, comprobamos
si el objetivo restante es igual a 0.
Si no es hoja, buscamos en sus hijos.
*/

int existeCamino(Nodo *raiz, int objetivo) {
	
    if (raiz == NULL) {
        return 0;
    }
	
    objetivo = objetivo - raiz->valor;
	
    if (raiz->izq == NULL && raiz->der == NULL) {
        return objetivo == 0;
    }
	
    return existeCamino(raiz->izq, objetivo) ||
           existeCamino(raiz->der, objetivo);
}

/* Bonus (RECURSIVA): cuenta cuantas hojas tiene el arbol. */
int contarHojas(Nodo *raiz) {
	
    if (raiz == NULL) {
        return 0;
    }
	
    if (raiz->izq == NULL && raiz->der == NULL) {
        return 1;
    }
	
    return contarHojas(raiz->izq) +
           contarHojas(raiz->der);
}

//Funcion para liberar memoria
void liberar(Nodo *raiz) {
	
    if (raiz == NULL) return;
	
    liberar(raiz->izq);
    liberar(raiz->der);
	
    free(raiz);
}

//PRUEBAS DEL EJERCICIO 1
void ejercicio1() {
	
    int claves[] = {50, 30, 70, 20, 40, 60, 80, 35, 40};
    int esperado[] = {20, 30, 35, 40, 50, 60, 70, 80};
	
    int recorrido[20];
    int n = 0;
    int ok = 1;
    int h;
    int i;
	
    Nodo *raiz = NULL;
	
    printf("\nEJERCICIO 1: ARBOL BINARIO ABB\n");
	
    /* Insertar valores */
    for (i = 0; i < 9; i++) {
        raiz = insertar(raiz, claves[i]);
    }
	
    /* Recorrido inorden */
    guardarInorden(raiz, recorrido, &n, 20);
	
    if (n != 8) {
        ok = 0;
    }
	
    for (i = 0; i < n && ok; i++) {
        if (recorrido[i] != esperado[i]) {
            ok = 0;
        }
    }
	
    printf("\nRecorrido Inorden: ");
	
    for (i = 0; i < n; i++) {
        printf("%d ", recorrido[i]);
    }
	
    printf("\nEsperado: 20 30 35 40 50 60 70 80");
    printf("\nResultado: %s\n", ok ? "OK" : "FALLO");
	
    /* Altura del arbol */
    h = altura(raiz);
	
    printf("\nAltura del arbol: %d", h);
    printf("\nEsperado: 4");
    printf("\nResultado: %s\n", h == 4 ? "OK" : "FALLO");
	
    /* Altura del arbol vacio */
    h = altura(NULL);
	
    printf("\nAltura del arbol vacio: %d", h);
    printf("\nEsperado: 0");
    printf("\nResultado: %s\n", h == 0 ? "OK" : "FALLO");
	
    liberar(raiz);
	
    printf("\nEjercicio 1 finalizado.\n");
}

//FUNCION PARA PROBAR EJERCICIO 2
void probar(Nodo *raiz, int objetivo, int esperado) {
	
    int obtenido = existeCamino(raiz, objetivo);
	
    printf("Suma %3d -> %d (esperado %d)  %s\n",
           objetivo,
           obtenido,
           esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

//PRUEBAS DEL EJERCICIO 2
void ejercicio2() {
	
    int hojas;
	
    printf("\nEJERCICIO 2: CAMINO CON SUMA\n");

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
                crear(11,
                    crear(7, NULL, NULL),
                    crear(2, NULL, NULL)
                ),
                NULL
            ),
            crear(8,
                crear(13, NULL, NULL),
                crear(4,
                    NULL,
                    crear(1, NULL, NULL)
                )
            )
        );

    /* Pruebas de caminos */
	
    printf("\n--- Pruebas de caminos ---\n\n");
	
    probar(raiz, 22, 1);
    probar(raiz, 26, 1);
    probar(raiz, 18, 1);
    probar(raiz, 27, 1);
    probar(raiz, 9, 0);
    probar(raiz, 30, 0);
    probar(NULL, 0, 0);
	
    /* Contar hojas */
	
    hojas = contarHojas(raiz);
	
    printf("\nBonus, hojas: %d (esperado 4)  %s\n",
           hojas,
           hojas == 4 ? "OK" : "FALLO");
			
    liberar(raiz);
	
    printf("\nEjercicio 2 finalizado.\n");
}

// MENU PRINCIPAL
int main() {
	
    int opcion;
	
    do {
        printf("\n==========MENU PRINCIPAL==========\n");
        printf("1. Ejercicio 1 - Arbol binario ABB\n");
        printf("2. Ejercicio 2 - Camino con suma\n");
        printf("3. Salir\n");
        printf("====================================\n");
        printf("Seleccione una opcion: ");
		
        if (scanf("%d", &opcion) != 1) {
            printf("\nEntrada no valida.\n");
			
            while (getchar() != '\n');
			
            opcion = 0;
            continue;
        }
		
        switch (opcion) {
			
            case 1:
                ejercicio1();
                break;
				
            case 2:
                ejercicio2();
                break;
				
            case 3:
                printf("\nSaliendo del programa...\n");
                break;
				
            default:
                printf("\nOpcion incorrecta. Intente nuevamente.\n");
        }

    } while (opcion != 3);
	
    return 0;
}
