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
 * Caso base:      1) si raiz es NULL, no hay camino -> devuelve 0
 *                 2) si es una hoja (izq == NULL && der == NULL), devuelve 1
 *                    si objetivo == raiz->valor, y 0 si no
 * Caso recursivo: resta raiz->valor al objetivo y verifica si existe camino
 *                 en el subarbol izquierdo O en el subarbol derecho
 */
int existeCamino(Nodo *raiz, int objetivo) {
    int restante;
	
    if (raiz == NULL) {
        return 0;
    }
	
	// si el nodo no tiene hijos, se llega al final
	// se verifica si el valor de la hoja es lo que faltaba para llegar a la suma
    if (raiz->izq == NULL && raiz->der == NULL) {
        if (objetivo == raiz->valor) {
            return 1; // la suma coincide exactamente
        } else {
            return 0; // la suma no coincide 
        }
    }
	
	// se resta el nodo actual al objetivo y se baja por ambos lados
    restante = objetivo - raiz->valor;
    // basta con que uno de los dos lados encuentre el camino
    return existeCamino(raiz->izq, restante) || existeCamino(raiz->der, restante);
}

/* Bonus (RECURSIVA): cuenta cuantas hojas tiene el arbol. */
int contarHojas(Nodo *raiz) {
    
	if (raiz == NULL) {
        return 0;
    }
    
    // si no tiene hijos, es una hoja y se devuelve 1
    if (raiz->izq == NULL && raiz->der == NULL) {
        return 1;
    }
    
    // si un nodo tiene un hijo, no es una hoja
    // se baja a su izquierda y a su derecha para contar las hojas
    // devuelve la suma de todas las hojas encontradas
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
