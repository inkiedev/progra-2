
#include <stdio.h>
#include <stdlib.h>

/*
 * Ejercicio 1: Arbol binario de busqueda (ABB)
 * En un ABB, los valores menores van a la izquierda y los mayores
 * a la derecha. Si un valor ya esta en el arbol, no se inserta otra vez.
 *
 * Ejercicio 2: Camino con suma
 * Un camino va desde la raiz hasta una HOJA (un nodo sin hijos).
 * existeCamino devuelve 1 si algun camino suma exactamente objetivo,
 * y 0 si ninguno lo hace.
 */

typedef struct Nodo {
    int valor;
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

/* Crea un nodo nuevo sin hijos (ya esta hecha). */
Nodo *nuevoNodo(int valor) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));
    if (n == NULL) return NULL;

    n->valor = valor;
    n->izq = NULL;
    n->der = NULL;
    return n;
}

/*
 * insertar (RECURSIVA, sin bucles): agrega valor al arbol y devuelve
 * la raiz del arbol resultante.
 * Caso base: cuando raiz es NULL, se crea un nodo nuevo.
 * Caso recursivo: si valor es menor se llama por la izquierda;
 * si es mayor se llama por la derecha. Si es igual, no se inserta.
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
 * Un arbol vacio (NULL) tiene altura 0 y un solo nodo tiene altura 1.
 * Caso base: cuando raiz es NULL, devuelve 0.
 * Caso recursivo: calcula la altura izquierda y derecha,
 * devuelve la mayor mas 1.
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

/* Crea un nodo con sus dos hijos (ya esta hecha). */
Nodo *crear(int valor, Nodo *izq, Nodo *der) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));
    if (n == NULL) return NULL;

    n->valor = valor;
    n->izq = izq;
    n->der = der;
    return n;
}

/*
 * existeCamino (RECURSIVA, sin bucles).
 * Caso base: si raiz es NULL, devuelve 0.
 * Si el nodo es una hoja, comprueba si su valor es igual al objetivo.
 * Caso recursivo: resta el valor actual al objetivo y busca
 * por la izquierda o por la derecha.
 */
int existeCamino(Nodo *raiz, int objetivo) {

    if (raiz == NULL) {
        return 0;
    }

    if (raiz->izq == NULL && raiz->der == NULL) {
        return raiz->valor == objetivo;
    }

    objetivo = objetivo - raiz->valor;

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

/* ---------- Funciones de prueba del ejercicio 1 ---------- */
void guardarInorden(Nodo *raiz, int arr[], int *n, int max) {
    if (raiz == NULL) return;
    guardarInorden(raiz->izq, arr, n, max);
    if (*n < max) arr[(*n)++] = raiz->valor;
    guardarInorden(raiz->der, arr, n, max);
}

/* ---------- Funciones de prueba del ejercicio 2 ---------- */
void probar(Nodo *raiz, int objetivo, int esperado) {
    int obtenido = existeCamino(raiz, objetivo);
    printf("Suma %3d -> %d (esperado %d)  %s\n", objetivo, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

/* ---------- No modificar: funciones originales ---------- */
void liberar(Nodo *raiz) {
    if (raiz == NULL) return;
    liberar(raiz->izq);
    liberar(raiz->der);
    free(raiz);
}

/* ---------- MAIN: pruebas de los dos ejercicios ---------- */
int main(void) {

    /* EJERCICIO 1 */
    int claves[] = {50, 30, 70, 20, 40, 60, 80, 35, 40};
    int esperado[] = {20, 30, 35, 40, 50, 60, 70, 80};
    int recorrido[20];
    int n = 0, i, ok, h;

    Nodo *raiz = NULL;

    printf("\n===== EJERCICIO 1: ABB =====\n");

    for (i = 0; i < 9; i++) {
        raiz = insertar(raiz, claves[i]);
    }

    guardarInorden(raiz, recorrido, &n, 20);

    ok = (n == 8);

    for (i = 0; i < n && ok; i++) {
        if (recorrido[i] != esperado[i]) ok = 0;
    }

    printf("Inorden:");

    for (i = 0; i < n; i++) {
        printf(" %d", recorrido[i]);
    }

    printf("\n         (esperado 20 30 35 40 50 60 70 80) %s\n",
           ok ? "OK" : "FALLO");

    h = altura(raiz);
    printf("Altura: %d (esperado 4) %s\n",
           h, h == 4 ? "OK" : "FALLO");

    h = altura(NULL);
    printf("Altura del arbol vacio: %d (esperado 0) %s\n",
           h, h == 0 ? "OK" : "FALLO");

    liberar(raiz);

    /* EJERCICIO 2 */

    /*
     *            5
     *          /   \
     *         4     8
     *        /     / \
     *      11     13   4
     *     /  \          \
     *    7    2          1
     */

    Nodo *raiz2 =
        crear(5,
              crear(4,
                    crear(11, crear(7, NULL, NULL), crear(2, NULL, NULL)),
                    NULL),
              crear(8,
                    crear(13, NULL, NULL),
                    crear(4, NULL, crear(1, NULL, NULL))));

    int hojas;

    printf("\n===== EJERCICIO 2: CAMINO CON SUMA =====\n");

    probar(raiz2, 22, 1);
    probar(raiz2, 26, 1);
    probar(raiz2, 18, 1);
    probar(raiz2, 27, 1);
    probar(raiz2, 9, 0);
    probar(raiz2, 30, 0);
    probar(NULL, 0, 0);

    hojas = contarHojas(raiz2);

    printf("Bonus, hojas: %d (esperado 4) %s\n",
           hojas, hojas == 4 ? "OK" : "FALLO");

    liberar(raiz2);

    return 0;
}
