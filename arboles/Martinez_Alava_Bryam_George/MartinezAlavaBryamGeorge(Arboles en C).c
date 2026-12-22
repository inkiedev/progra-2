// Práctica 2: Árboles en C
// Nombre: Bryam George Martinez Alava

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
    n->valor = valor;
    n->izq = NULL;
    n->der = NULL;
    return n;
}

/* Crea un nodo con sus dos hijos (ya esta hecha). */
Nodo *crear(int valor, Nodo *izq, Nodo *der) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));
    n->valor = valor;
    n->izq = izq;
    n->der = der;
    return n;
}

/* ---------- EJERCICIO 1 ---------- */

/*
 * insertar (RECURSIVA, sin bucles): agrega valor al arbol y devuelve
 * la raiz del arbol resultante.
 * Caso base:      raiz == NULL: se crea y se devuelve el nodo nuevo.
 * Caso recursivo: si valor < raiz->valor, raiz->izq = insertar(raiz->izq, valor);
 *                 si valor > raiz->valor, raiz->der = insertar(raiz->der, valor);
 *                 si es igual, no se inserta.
 */
Nodo *insertar(Nodo *raiz, int valor) {
    if (raiz == NULL)
        return nuevoNodo(valor);
    if (valor < raiz->valor)
        raiz->izq = insertar(raiz->izq, valor);
    else if (valor > raiz->valor)
        raiz->der = insertar(raiz->der, valor);
    return raiz;
}

/*
 * altura (RECURSIVA, sin bucles): numero de niveles del arbol.
 * Un arbol vacio (NULL) tiene altura 0 y un solo nodo tiene altura 1.
 * Caso base:      raiz == NULL: devuelve 0.
 * Caso recursivo: 1 + el mayor entre altura(izq) y altura(der).
 */
int altura(Nodo *raiz) {
    int hi, hd;
    if (raiz == NULL)
        return 0;
    hi = altura(raiz->izq);
    hd = altura(raiz->der);
    return 1 + (hi > hd ? hi : hd);
}

/* ---------- EJERCICIO 2 ---------- */

/*
 * existeCamino (RECURSIVA, sin bucles).
 * Caso base:      raiz == NULL: devuelve 0 (no hay caminos);
 *                 raiz es hoja: devuelve 1 si lo que falta (objetivo - valor) es 0.
 * Caso recursivo: se resta raiz->valor al objetivo y se busca en izq o der.
 */
int existeCamino(Nodo *raiz, int objetivo) {
    int resto;
    if (raiz == NULL)
        return 0;
    resto = objetivo - raiz->valor;
    if (raiz->izq == NULL && raiz->der == NULL)
        return resto == 0;
    return existeCamino(raiz->izq, resto) || existeCamino(raiz->der, resto);
}

/* Bonus (RECURSIVA): cuenta cuantas hojas tiene el arbol. */
int contarHojas(Nodo *raiz) {
    if (raiz == NULL)
        return 0;
    if (raiz->izq == NULL && raiz->der == NULL)
        return 1;
    return contarHojas(raiz->izq) + contarHojas(raiz->der);
}

/* ---------- No modificar lo de abajo ---------- */
void guardarInorden(Nodo *raiz, int arr[], int *n, int max) {
    if (raiz == NULL) return;
    guardarInorden(raiz->izq, arr, n, max);
    if (*n < max) arr[(*n)++] = raiz->valor;
    guardarInorden(raiz->der, arr, n, max);
}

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

void ejercicio1(void) {
    int claves[]   = {50, 30, 70, 20, 40, 60, 80, 35, 40};  /* el 40 se repite */
    int esperado[] = {20, 30, 35, 40, 50, 60, 70, 80};
    int recorrido[20];
    int n = 0, i, ok, h;
    Nodo *raiz = NULL;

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

void ejercicio2(void) {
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

    printf("\n");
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
}

int main(void) {
    ejercicio1();
    ejercicio2();
    return 0;
}