//Nombre: Juan Fernando Caldas Muñoz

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
 * Caso base:      Si la raiz es NULL va a devolver 0 ya que no habra camino, pero si es una hoja va a devolver 1 si el objetivo restante es 0
 * Caso recursivo: Se restara el valor del nodo al objetivo y va a buscar recursivamente en sus hijos
 */
int existeCamino(Nodo *raiz, int objetivo) {
    
    if(raiz == NULL){
    	return 0;
	}
	
	objetivo = objetivo - raiz->valor;
	
	if(raiz->izq == NULL && raiz->der == NULL){ //Se comprueba si llegamos a una hoja
		
		if(objetivo == 0){
			return 1;
		}else{
			return 0;
		}
		
	}
	
	if(existeCamino(raiz->izq, objetivo) == 1){ //Se busca por la izquierda
		return 1;
	}
	
	if(existeCamino(raiz->der, objetivo) == 1){ //Se busca por la derecha
		return 1;
	}
	
	return 0; //Si no se encontro ningun camino
}

/* Bonus (RECURSIVA): cuenta cuantas hojas tiene el arbol. */
int contarHojas(Nodo *raiz) {
    
    if(raiz == NULL){
    	return 0;
	}
	
	if( (raiz->izq == NULL) && (raiz->der == NULL) ){
		return 1;
	}
	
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
