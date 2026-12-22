#include <stdio.h>
#include <stdlib.h>

typedef struct Nodo {
    int valor;
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

/* Crea un nodo nuevo sin hijos */
Nodo *nuevoNodo(int valor) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));
    n->valor = valor;
    n->izq = NULL;
    n->der = NULL;
    return n;
}

/* Crea un nodo con sus dos hijos */
Nodo *crear(int valor, Nodo *izq, Nodo *der) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));
    n->valor = valor;
    n->izq = izq;
    n->der = der;
    return n;
}

/* Libera la memoria del arbol */
void liberar(Nodo *raiz) {
    if (raiz == NULL) return;
    liberar(raiz->izq);
    liberar(raiz->der);
    free(raiz);
}

/* --- EJERCICIO 1 --- */

/*
 * Caso base:      si raiz es NULL crea el nodo, o si el valor ya existe no hace nada
 * Caso recursivo: si valor es menor inserta a la izquierda, si es mayor a la derecha
 */
Nodo *insertar(Nodo *raiz, int valor) {
    if (raiz == NULL) {
        return nuevoNodo(valor);
    }
    if (valor < raiz->valor) {
        raiz->izq = insertar(raiz->izq, valor);
    } else if (valor > raiz->valor) {
        raiz->der = insertar(raiz->der, valor);
    }
    return raiz;
}

/*
 * Caso base:      si raiz es NULL devuelve 0
 * Caso recursivo: calcula la altura izquierda y derecha, y devuelve la mayor mas 1
 */
int altura(Nodo *raiz) {
    int izq, der;
    if (raiz == NULL) {
        return 0;
    }
    izq = altura(raiz->izq);
    der = altura(raiz->der);
    if (izq > der) {
        return izq + 1;
    }
    return der + 1;
}

void guardarInorden(Nodo *raiz, int arr[], int *n, int max) {
    if (raiz == NULL) return;
    guardarInorden(raiz->izq, arr, n, max);
    if (*n < max) arr[(*n)++] = raiz->valor;
    guardarInorden(raiz->der, arr, n, max);
}

void ejecutarEjercicio1(void) {
    int claves[]   = {50, 30, 70, 20, 40, 60, 80, 35, 40};
    int esperado[] = {20, 30, 35, 40, 50, 60, 70, 80};
    int recorrido[20];
    int n = 0, i, ok, h;
    Nodo *raiz = NULL;

    printf("\n--- Ejercicio 1: Arbol binario de busqueda ---\n");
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

    liberar(raiz);
}

/* --- EJERCICIO 2 --- */

/*
 * Caso base:      si raiz es NULL devuelve 0; si es hoja revisa si su valor es igual al objetivo
 * Caso recursivo: busca en el hijo izquierdo o derecho restando el valor actual al objetivo
 */
int existeCamino(Nodo *raiz, int objetivo) {
    int falta;
    if (raiz == NULL) {
        return 0;
    }
    if (raiz->izq == NULL && raiz->der == NULL) {
        if (raiz->valor == objetivo) {
            return 1;
        }
        return 0;
    }
    falta = objetivo - raiz->valor;
    return existeCamino(raiz->izq, falta) || existeCamino(raiz->der, falta);
}

/*
 * Caso base:      si raiz es NULL devuelve 0; si no tiene hijos devuelve 1
 * Caso recursivo: suma las hojas de la izquierda y de la derecha
 */
int contarHojas(Nodo *raiz) {
    if (raiz == NULL) {
        return 0;
    }
    if (raiz->izq == NULL && raiz->der == NULL) {
        return 1;
    }
    return contarHojas(raiz->izq) + contarHojas(raiz->der);
}

void probar(Nodo *raiz, int objetivo, int esperado) {
    int obtenido = existeCamino(raiz, objetivo);
    printf("Suma %3d -> %d (esperado %d)  %s\n", objetivo, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

void ejecutarEjercicio2(void) {
    Nodo *raiz =
        crear(5,
              crear(4,
                    crear(11, crear(7, NULL, NULL), crear(2, NULL, NULL)),
                    NULL),
              crear(8,
                    crear(13, NULL, NULL),
                    crear(4, NULL, crear(1, NULL, NULL))));
    int hojas;

    printf("\n--- Ejercicio 2: Camino con suma ---\n");
    probar(raiz, 22, 1);
    probar(raiz, 26, 1);
    probar(raiz, 18, 1);
    probar(raiz, 27, 1);
    probar(raiz,  9, 0);
    probar(raiz, 30, 0);
    probar(NULL,  0, 0);

    hojas = contarHojas(raiz);
    printf("Bonus, hojas: %d (esperado 4)  %s\n", hojas, hojas == 4 ? "OK" : "FALLO");

    liberar(raiz);
}

/* --- MENU PRINCIPAL --- */

int main(void) {
    int opcion;

    do {
        printf("MENU\n");
        printf("1. Ejercicio 1 (Arbol binario de busqueda)\n");
        printf("2. Ejercicio 2 (Camino con suma)\n");
        printf("0. Salir\n");
        printf("Elige una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                ejecutarEjercicio1();
                break;
            case 2:
                ejecutarEjercicio2();
                break;
            case 0:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opcion no valida.\n");
        }
    } while (opcion != 0);

    return 0;
}