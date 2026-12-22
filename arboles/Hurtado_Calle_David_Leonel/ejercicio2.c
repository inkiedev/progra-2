#include <stdio.h>
#include <stdlib.h>

/* Nombre: David Leonel Hurtado Calle
   Fecha: 15/12/2026                  */
   
/*
- Ejercicio 2: Camino con suma
- Un camino va desde la raiz hasta una HOJA (un nodo sin hijos).
- existeCamino devuelve 1 si algun camino suma exactamente objetivo,
- y 0 si ninguno lo hace.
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
- existeCamino (RECURSIVA, sin bucles).
- Caso base:      Si raiz == NULL devuelve 0. Si el nodo es una hoja (sin hijos),
-                 devuelve 1 si su valor iguala al objetivo restante, o 0 si no.
- Caso recursivo: Se resta el valor actual al objetivo y se verifica si existe
-                 un camino valido en el subarbol izquierdo o en el derecho.
 */
int existeCamino(Nodo *raiz, int objetivo) {
    /* Caso base 1: rama vacia, no hay camino posible */
    if (raiz == NULL) {
        return 0;
    }

    /* Caso base 2: se alcanza una hoja; se evalua si completa la suma exacta */
    if (raiz->izq == NULL && raiz->der == NULL) {
        return (raiz->valor == objetivo);
    }

    /* Caso recursivo: se descuenta el nodo actual y se explora izquierda o derecha */
    int restante = objetivo - raiz->valor;
    return existeCamino(raiz->izq, restante) || existeCamino(raiz->der, restante);
}

/* Bonus (RECURSIVA): cuenta cuantas hojas tiene el arbol. */
int contarHojas(Nodo *raiz) {
    /* Caso base 1: subarbol vacio aporta 0 hojas */
    if (raiz == NULL) {
        return 0;
    }

    /* Caso base 2: nodo sin hijos se contabiliza como 1 hoja */
    if (raiz->izq == NULL && raiz->der == NULL) {
        return 1;
    }

    /* Caso recursivo: se suman las hojas encontradas en ambos subarboles */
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
-            5
-          /   \
-         4     8
-        /     / \
-      11     13   4
-     /  \          \
-    7    2          1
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