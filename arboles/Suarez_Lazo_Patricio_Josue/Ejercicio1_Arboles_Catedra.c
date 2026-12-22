#include <stdio.h>
#include <stdlib.h>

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
- Caso base:      Si el subarbol actual es NULL, se crea y devuelve un nuevo nodo
-                 con el valor. Si el valor ya existe en el nodo actual
-                 (valor == raiz->valor), se devuelve raiz sin hacer cambios.
- Caso recursivo: Si valor es menor que raiz->valor, se inserta recursivamente en
-                 el subarbol izquierdo; si es mayor, en el subarbol derecho.
 */
Nodo *insertar(Nodo *raiz, int valor) {
    if (raiz == NULL) {
        return nuevoNodo(valor);
    }

    if (valor < raiz->valor) {
        raiz->izq = insertar(raiz->izq, valor);
    } else if (valor > raiz->valor) {
        raiz->der = insertar(raiz->der, valor);
    }

    return raiz;
}

/*
- altura (RECURSIVA, sin bucles): numero de niveles del arbol.
- Un arbol vacio (NULL) tiene altura 0 y un solo nodo tiene altura 1.
- Caso base:      Si raiz es NULL (arbol o subarbol vacio), devuelve 0.
- Caso recursivo: Calcula la altura del subarbol izquierdo y del derecho, y
-                 devuelve 1 (el nivel del nodo actual) mas el mayor de ambos.
 */
int altura(Nodo *raiz) {
    int altIzq, altDer;

    if (raiz == NULL) {
        return 0;
    }

    altIzq = altura(raiz->izq);
    altDer = altura(raiz->der);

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