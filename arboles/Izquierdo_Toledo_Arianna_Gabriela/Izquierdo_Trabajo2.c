/*Arianna Izquierdo Toledo
15 de Diciembre de 2026*/
#include <stdio.h>
#include <stdlib.h>

/* ESTRUCTURA DEL NODO */
typedef struct Nodo {
    int valor;
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

/* EJERCICIO 1: ARBOL BINARIO DE BUSQUEDA*/

/* Crea un nodo nuevo sin hijos */
Nodo *nuevoNodo(int valor) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));

    n->valor = valor;
    n->izq = NULL;
    n->der = NULL;

    return n;
}

/*
 * Caso base: cuando la raiz es NULL, se crea un nodo.
 * Caso recursivo: compara el valor y llama nuevamente
 * a insertar por la izquierda o derecha.
 */
Nodo *insertar(Nodo *raiz, int valor) {

    // Caso base
    if (raiz == NULL) {
        return nuevoNodo(valor);
    }

    // Insercion por la izquierda
    if (valor < raiz->valor) {
        raiz->izq = insertar(raiz->izq, valor);
    }

    // Insercion por la derecha
    else if (valor > raiz->valor) {
        raiz->der = insertar(raiz->der, valor);
    }

    // Si el valor ya existe, no se inserta
    return raiz;
}

/*
 * Caso base: si la raiz es NULL, devuelve 0.
 * Caso recursivo: calcula las alturas izquierda y derecha
 * y devuelve la mayor mas uno.
 */
int altura(Nodo *raiz) {
    int izq, der;

    // Caso base
    if (raiz == NULL) {
        return 0;
    }

    // Caso recursivo
    izq = altura(raiz->izq);
    der = altura(raiz->der);

    if (izq > der) {
        return izq + 1;
    } else {
        return der + 1;
    }
}

//recorrido inOrden
void guardarInorden(Nodo *raiz, int arr[], int *n, int max) {

    if (raiz == NULL) return;

    guardarInorden(raiz->izq, arr, n, max);

    if (*n < max) {
        arr[(*n)++] = raiz->valor;
    }

    guardarInorden(raiz->der, arr, n, max);
}

/* EJERCICIO 2: CAMINO CON SUMA

 Crea un nodo con sus dos hijos */
Nodo *crear(int valor, Nodo *izq, Nodo *der) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));

    n->valor = valor;
    n->izq = izq;
    n->der = der;

    return n;
}

/*
 * Caso base: si la raiz es NULL, devuelve 0.
 * Si es una hoja, comprueba si su valor es igual al objetivo.
 * Caso recursivo: resta el valor actual y busca por
 * la izquierda o derecha.
 */
int existeCamino(Nodo *raiz, int objetivo) {

    // Caso base: arbol vacio
    if (raiz == NULL) {
        return 0;
    }

    // Caso base: llegamos a una hoja
    if (raiz->izq == NULL && raiz->der == NULL) {
        return raiz->valor == objetivo;
    }

    // Caso recursivo
    return existeCamino(raiz->izq, objetivo - raiz->valor) ||
           existeCamino(raiz->der, objetivo - raiz->valor);
}

/*
 * Caso base: si la raiz es NULL, devuelve 0.
 * Si es una hoja, devuelve 1.
 * Caso recursivo: suma las hojas de ambos subarboles.
 */
int contarHojas(Nodo *raiz) {

    // Caso base: arbol vacio
    if (raiz == NULL) {
        return 0;
    }

    // Caso base: encontramos una hoja
    if (raiz->izq == NULL && raiz->der == NULL) {
        return 1;
    }

    // Caso recursivo
    return contarHojas(raiz->izq) +
           contarHojas(raiz->der);
}

void liberar(Nodo *raiz) {

    if (raiz == NULL) return;

    liberar(raiz->izq);
    liberar(raiz->der);

    free(raiz);
}

int main(void) {

    Nodo *arbolABB = NULL;

    //ejercicio 1
    int claves[] = {50, 30, 70, 20, 40, 60, 80, 35, 40};

    //ejercicio 2
    Nodo *arbolCamino =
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

    int opcion, op;
    int recorrido[20];
    int n, i, h, objetivo, resultado;

    do {
        printf("\n-------------- MENU PRINCIPAL --------------\n");
        printf("1. Ejercicio 1 - Arbol binario de busqueda\n");
        printf("2. Ejercicio 2 - Camino con suma\n");
        printf("3. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {

            case 1:

                do {
                    printf("\n---------- EJERCICIO 1: ABB ----------\n");
                    printf("1. Insertar valores\n");
                    printf("2. Mostrar recorrido inorden\n");
                    printf("3. Mostrar altura del arbol\n");
                    printf("4. Mostrar altura de un arbol vacio\n");
                    printf("5. Regresar al menu principal\n");
                    printf("Seleccione una opcion: ");
                    scanf("%d", &op);

                    switch (op) {

                        case 1:

                            for (i = 0; i < 9; i++) {
                                arbolABB = insertar(arbolABB, claves[i]);
                            }

                            printf("\nValores insertados correctamente.\n");
                            printf("El valor 40 repetido no se inserta.\n");
                            break;

                        case 2:

                            n = 0;

                            guardarInorden(arbolABB, recorrido, &n, 20);

                            printf("\nRecorrido inorden: ");

                            for (i = 0; i < n; i++) {
                                printf("%d ", recorrido[i]);
                            }

                            printf("\n");
                            break;

                        case 3:

                            h = altura(arbolABB);

                            printf("\nAltura del arbol: %d\n", h);
                            break;

                        case 4:

                            h = altura(NULL);

                            printf("\nAltura del arbol vacio: %d\n", h);
                            break;

                        case 5:
                            printf("\nRegresando al menu principal.\n");
                            break;

                        default:
                            printf("\nOpcion invalida.\n");
                    }

                } while (op != 5);

                break;
                
            case 2:

                do {
                    printf("\n---------- EJERCICIO 2: CAMINO CON SUMA ----------\n");
                    printf("1. Comprobar camino con suma 22\n");
                    printf("2. Comprobar camino con suma 26\n");
                    printf("3. Comprobar camino con suma 18\n");
                    printf("4. Comprobar camino con suma 27\n");
                    printf("5. Comprobar camino con suma 9\n");
                    printf("6. Comprobar camino con suma 30\n");
                    printf("7. Contar hojas\n");
                    printf("8. Comprobar arbol vacio\n");
                    printf("9. Regresar al menu principal\n");
                    printf("Seleccione una opcion: ");
                    scanf("%d", &op);

                    switch (op) {

                        case 1:
                            objetivo = 22;
                            resultado = existeCamino(arbolCamino, objetivo);
                            printf("\nSuma %d -> %d\n", objetivo, resultado);
                            break;

                        case 2:
                            objetivo = 26;
                            resultado = existeCamino(arbolCamino, objetivo);
                            printf("\nSuma %d -> %d\n", objetivo, resultado);
                            break;

                        case 3:
                            objetivo = 18;
                            resultado = existeCamino(arbolCamino, objetivo);
                            printf("\nSuma %d -> %d\n", objetivo, resultado);
                            break;

                        case 4:
                            objetivo = 27;
                            resultado = existeCamino(arbolCamino, objetivo);
                            printf("\nSuma %d -> %d\n", objetivo, resultado);
                            break;

                        case 5:
                            objetivo = 9;
                            resultado = existeCamino(arbolCamino, objetivo);
                            printf("\nSuma %d -> %d\n", objetivo, resultado);
                            break;

                        case 6:
                            objetivo = 30;
                            resultado = existeCamino(arbolCamino, objetivo);
                            printf("\nSuma %d -> %d\n", objetivo, resultado);
                            break;

                        case 7:
                            h = contarHojas(arbolCamino);
                            printf("\nCantidad de hojas: %d\n", h);
                            break;

                        case 8:
                            resultado = existeCamino(NULL, 0);
                            printf("\nArbol vacio -> %d\n", resultado);
                            break;

                        case 9:
                            printf("\nRegresando al menu principal.\n");
                            break;

                        default:
                            printf("\nOpcion invalida.\n");
                    }

                } while (op != 9);

                break;

            case 3:
                printf("\nPrograma finalizado.\n");
                break;

            default:
                printf("\nOpcion invalida.\n");
        }

    } while (opcion != 3);

    //libera memoria de los 2 arboles
    liberar(arbolABB);
    liberar(arbolCamino);

    return 0;
}
