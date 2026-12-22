
#include <stdio.h>
#include <stdlib.h>

/*
 * Ejercicio 2: Camino con suma
 * Un camino va desde la raiz hasta una HOJA.
 */

typedef struct Nodo {
    int valor;
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

/* Crea un nodo con sus dos hijos */
Nodo *crear(int valor, Nodo *izq, Nodo *der) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));

    n->valor = valor;
    n->izq = izq;
    n->der = der;

    return n;
}

/*
 * existeCamino (RECURSIVA, sin bucles).
 *
 * Caso base:
 * 1. Si raiz == NULL, devuelve 0.
 * 2. Si es hoja, compara su valor con objetivo.
 *
 * Caso recursivo:
 * Resta el valor actual al objetivo y busca
 * por la izquierda o por la derecha.
 */

int existeCamino(Nodo *raiz, int objetivo) {

    // Caso base: arbol vacio
    if (raiz == NULL) {
        return 0;
    }

    // Caso base: encontramos una hoja
    if (raiz->izq == NULL && raiz->der == NULL) {
        return objetivo == raiz->valor;
    }

    // Caso recursivo
    int restante = objetivo - raiz->valor;

    return existeCamino(raiz->izq, restante) ||
           existeCamino(raiz->der, restante);
}

/*
 * contarHojas (RECURSIVA).
 *
 * Caso base:
 * Si raiz == NULL, devuelve 0.
 * Si es hoja, devuelve 1.
 *
 * Caso recursivo:
 * Suma las hojas del subarbol izquierdo
 * y del subarbol derecho.
 */

int contarHojas(Nodo *raiz) {

    // Caso base: arbol vacio
    if (raiz == NULL) {
        return 0;
    }

    // Caso base: encontramos una hoja
    if (raiz->izq == NULL && raiz->der == NULL) {
        return 1;
    }

    // Caso recursivo
    return contarHojas(raiz->izq) +
           contarHojas(raiz->der);
}

/* ---------- No modificar lo de abajo ---------- */

void liberar(Nodo *raiz) {
    if (raiz == NULL) return;

    liberar(raiz->izq);
    liberar(raiz->der);

    free(raiz);
}

void probar(Nodo *raiz, int objetivo, int esperado) {
    int obtenido = existeCamino(raiz, objetivo);

    printf("Suma %3d -> %d (esperado %d)  %s\n",
           objetivo, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

int main(void) {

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
                    crear(2, NULL, NULL)),
                NULL),
            crear(8,
                crear(13, NULL, NULL),
                crear(4, NULL,
                    crear(1, NULL, NULL))));

    int hojas;

    probar(raiz, 22, 1);
    probar(raiz, 26, 1);
    probar(raiz, 18, 1);
    probar(raiz, 27, 1);
    probar(raiz, 9, 0);
    probar(raiz, 30, 0);
    probar(NULL, 0, 0);

    hojas = contarHojas(raiz);

    printf("Bonus, hojas: %d (esperado 4)  %s\n",
           hojas, hojas == 4 ? "OK" : "FALLO");

    liberar(raiz);

    return 0;
}

