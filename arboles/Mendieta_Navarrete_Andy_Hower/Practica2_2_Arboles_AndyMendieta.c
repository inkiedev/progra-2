#include <stdio.h>
#include <stdlib.h>

/*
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
 * Caso base:      Si la raiz es NULL, retornar 0.
 *                 Si es una hoja, comprobar si su valor es igual al objetivo.
 * Caso recursivo: Restar el valor de la raiz al objetivo y buscar
 *                 recursivamente en los subarboles izquierdo y derecho.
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

/* ---------- No modificar lo de abajo ---------- */
void liberar(Nodo *raiz) {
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
    return 0;
}