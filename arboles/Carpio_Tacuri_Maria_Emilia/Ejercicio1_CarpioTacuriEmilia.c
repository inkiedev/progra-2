
#include <stdio.h>
#include <stdlib.h>

/*
 * Ejercicio 1: Arbol binario de busqueda (ABB)
 * Los valores menores van a la izquierda y los mayores
 * a la derecha. No se permiten valores repetidos.
 */

typedef struct Nodo {
    int valor;
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

/* Crea un nodo nuevo */
Nodo *nuevoNodo(int valor) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));

    n->valor = valor;
    n->izq = NULL;
    n->der = NULL;

    return n;
}

/*
 * insertar (RECURSIVA, sin bucles)
 *
 * Caso base:
 * Cuando raiz == NULL, creamos un nuevo nodo.
 *
 * Caso recursivo:
 * Si el valor es menor, buscamos por la izquierda.
 * Si es mayor, buscamos por la derecha.
 * Si es igual, no insertamos.
 */

Nodo *insertar(Nodo *raiz, int valor) {

    // Caso base
    if (raiz == NULL) {
        return nuevoNodo(valor);
    }

    // Caso recursivo
    if (valor < raiz->valor) {
        raiz->izq = insertar(raiz->izq, valor);
    }
    else if (valor > raiz->valor) {
        raiz->der = insertar(raiz->der, valor);
    }

    return raiz;
}

/*
 * altura (RECURSIVA, sin bucles)
 *
 * Caso base:
 * Cuando raiz == NULL, devuelve 0.
 *
 * Caso recursivo:
 * Calculamos la altura izquierda y derecha.
 * Devolvemos la mayor altura + 1.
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
    }
    else {
        return derecha + 1;
    }
}

/* ---------- No modificar lo de abajo ---------- */

void guardarInorden(Nodo *raiz, int arr[], int *n, int max) {
    if (raiz == NULL) return;

    guardarInorden(raiz->izq, arr, n, max);

    if (*n < max)
        arr[(*n)++] = raiz->valor;

    guardarInorden(raiz->der, arr, n, max);
}

void liberar(Nodo *raiz) {
    if (raiz == NULL) return;

    liberar(raiz->izq);
    liberar(raiz->der);

    free(raiz);
}

int main(void) {

    int claves[] = {50, 30, 70, 20, 40, 60, 80, 35, 40};

    int esperado[] = {20, 30, 35, 40, 50, 60, 70, 80};

    int recorrido[20];

    int n = 0, i, ok, h;

    Nodo *raiz = NULL;

    for (i = 0; i < 9; i++)
        raiz = insertar(raiz, claves[i]);

    guardarInorden(raiz, recorrido, &n, 20);

    ok = (n == 8);

    for (i = 0; i < n && ok; i++)
        if (recorrido[i] != esperado[i])
            ok = 0;

    printf("Inorden:");

    for (i = 0; i < n; i++)
        printf(" %d", recorrido[i]);

    printf("\n         (esperado 20 30 35 40 50 60 70 80)  %s\n",
           ok ? "OK" : "FALLO");

    h = altura(raiz);

    printf("Altura: %d (esperado 4)  %s\n",
           h, h == 4 ? "OK" : "FALLO");

    h = altura(NULL);

    printf("Altura del arbol vacio: %d (esperado 0)  %s\n",
           h, h == 0 ? "OK" : "FALLO");

    liberar(raiz);

    return 0;
}
