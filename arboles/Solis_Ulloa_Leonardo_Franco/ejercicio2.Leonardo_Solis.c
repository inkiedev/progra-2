//Ejercicio 2: Camino con suma
//Nombre: Leonardo Franco Solis Ulloa
#include <stdio.h>
#include <stdlib.h>

/*
 * Ejercicio 2: Camino con suma
 * Un camino va desde la raiz hata una HOJA.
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
 * Caso base: si tenemos la raiz es NULL, y por eso devuelve 0.
 * Si es una hoja, comprueba si el objetivo restante es 0.
 * Caso recursivo: resta el valor del nodo y busca
 * por la izquierda o por la derecha.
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

/*
 * contarHojas (RECURSIVA).
 * Caso base: si raiz es NULL, devuelve 0.
 * Si es una hoja, devuelve 1.
 * Caso recursivo: suma las hojas de ambos hijos.
 */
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
    printf("Suma %3d -> %d (esperado %d) %s\n",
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
                    crear(4,
                          NULL,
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

    printf("Bonus, hojas: %d (esperado 4) %s\n",
           hojas, hojas == 4 ? "OK" : "FALLO");

    liberar(raiz);
    return 0;
}
