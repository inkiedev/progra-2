#include <stdio.h>
#include <stdlib.h>

/*
 * Ejercicio 1: Arbol binario de busqueda (ABB)
 * En un ABB, los valores menores van a la izquierda y los mayores
 * a la derecha. Si un valor ya esta en el arbol, no se inserta otra vez.
 */
 
  //URIEL RODRIGUEZ SERRANO 
 //15-12-2026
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
 * insertar (RECURSIVA, sin bucles): agrega valor al arbol y devuelve
 * la raiz del arbol resultante.
 * Caso base:     	Cuando no hay nodos en la raiz
 * Caso recursivo: Cuando hay nodos, debemos desplazarnos en base al valor de cada nodo para insertar correctamente
 */
Nodo *insertar(Nodo *raiz, int valor) {
	if(raiz==NULL){
		return nuevoNodo(valor);
	}
	else{
		if(valor<raiz->valor){
			raiz->izq = insertar(raiz->izq, valor);
			insertar(raiz->izq,valor);
		}
		else if(valor>raiz->valor){
			raiz->der = insertar(raiz->der, valor);
			insertar(raiz->der,valor);
		}
	}
    /* TODO: escribe tu solucion aqui */
    return raiz;
}

/*
 * altura (RECURSIVA, sin bucles): numero de niveles del arbol.
 * Un arbol vacio (NULL) tiene altura 0 y un solo nodo tiene altura 1.
 * Caso base:      Cuando el arbol esta vacio.
 * Caso recursivo: Cuando hay altura, debemos desplazarnos por la izquierda de nuestro arbol y la derecha, para poder comparar cual de las 2 alturas es la mayor.
 */
int altura(Nodo *raiz) {
	if(raiz==NULL){
		return 0;
	}
	int h1=altura(raiz->izq);
	int h2=altura(raiz->der);
	if(h1>=h2){
		return 1+h1;
	}else{
		return 1+h2;
	}
    /* TODO: escribe tu solucion aqui */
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
