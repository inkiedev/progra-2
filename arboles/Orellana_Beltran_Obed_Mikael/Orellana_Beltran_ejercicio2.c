// Nombre: Orellana Beltran Obed Mikael
// Fecha: 15/12/2026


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
 * Caso base:      si raiz es NULL no hay camino, devuelvo 0. Si el nodo es hoja
 *                 (sin hijos), devuelvo 1 solo si su valor es justo lo que falta
 * Caso recursivo: si el nodo tiene hios, le resto su valor al objetivo y busco en el
 *                 hijo izquierdo o en el derecho con lo que falta, basta con que uno de los
 *                 dos de 1, entonces hay camino
 */
int existeCamino(Nodo *raiz, int objetivo) {
    if (raiz == NULL)
        return 0;

    if (raiz->izq == NULL && raiz->der == NULL)
        return raiz->valor == objetivo;

    return existeCamino(raiz->izq, objetivo - raiz->valor) ||
           existeCamino(raiz->der, objetivo - raiz->valor);
}

/* Bonus (RECURSIVA): cuenta cuantas hojas tiene el arbol. */
int contarHojas(Nodo *raiz) {
    /* caso base: arbol vacio no tiene hojas, y un nodo sin hijos es 1 hoja */
    if (raiz == NULL)
        return 0;
    if (raiz->izq == NULL && raiz->der == NULL)
        return 1;

    /* caso recursivo: sumo las hojas de los dos lados */
    return contarHojas(raiz->izq) + contarHojas(raiz->der);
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
