#include <stdio.h>
#include <stdlib.h>

/* Nombre: David Leonel Hurtado Calle
   Fecha: 15/12/2026                  */

/*
- Ejercicio 1: Arbol binario de busqueda (ABB)
- En un ABB, los valores menores van a la izquierda y los mayores
- a la derecha. Si un valor ya esta en el arbol, no se inserta otra vez.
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

/*
- insertar (RECURSIVA, sin bucles): agrega valor al arbol y devuelve
- la raiz del arbol resultante.
- Caso base:      Si el subarbol actual es NULL (se crea y devuelve un nodo nuevo)
-                 o si valor == raiz->valor (se ignora el duplicado y se devuelve raiz).
- Caso recursivo: Si valor < raiz->valor se avanza por el subarbol izquierdo;
-                 si valor > raiz->valor se avanza por el derecho.
 */
Nodo *insertar(Nodo *raiz, int valor) {
    /* Caso base 1: posicion vacia encontrada, se crea y enlaza el nuevo nodo */
    if (raiz == NULL) {
        return nuevoNodo(valor);
    }

    /* Caso recursivo: se desciende segun la propiedad de orden del ABB */
    if (valor < raiz->valor) {
        raiz->izq = insertar(raiz->izq, valor);
    } else if (valor > raiz->valor) {
        raiz->der = insertar(raiz->der, valor);
    }
    /* Caso base 2 implicito: si valor == raiz->valor, no se inserta nada */

    return raiz;
}

/*
- altura (RECURSIVA, sin bucles): numero de niveles del arbol.
- Un arbol vacio (NULL) tiene altura 0 y un solo nodo tiene altura 1.
- Caso base:      Si raiz == NULL, la altura es 0.
- Caso recursivo: Se calcula la altura de ambos subarboles y se devuelve
-                 1 (nivel actual) + la mayor de las dos alturas.
 */
int altura(Nodo *raiz) {
    /* Caso base: arbol o subarbol vacio */
    if (raiz == NULL) {
        return 0;
    }

    /* Caso recursivo: se obtiene la profundidad de cada rama */
    int altIzq = altura(raiz->izq);
    int altDer = altura(raiz->der);

    /* Se retorna el nivel actual sumado a la rama mas profunda */
    return 1 + (altIzq > altDer ? altIzq : altDer);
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

int main(void) {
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
    return 0;
}