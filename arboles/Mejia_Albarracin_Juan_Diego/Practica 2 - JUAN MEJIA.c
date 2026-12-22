#include <stdio.h>
#include <stdlib.h>

typedef struct Nodo {
    int valor;
    struct Nodo *izq, *der;
} Nodo;

Nodo *raiz1 = NULL, *raiz2;
int entero, resAltura, resCamino, resHojas, resInorden[50], nInorden;

void leerEntero(char mensaje[]);
Nodo *crear(int valor, Nodo *izq, Nodo *der);
void insertar(int valor);
void insertarEn(Nodo *a, int valor);
void altura(Nodo *a, int nivel);
void guardarInorden(Nodo *a);
void existeCamino(Nodo *a, int objetivo);
void contarHojas(Nodo *a);

int main() {
    int op, sub, i;
    int claves[9] = {50, 30, 70, 20, 40, 60, 80, 35, 40};
    int objetivos[6] = {22, 26, 18, 27, 9, 30};

    raiz2 = crear(5, crear(4, crear(11, crear(7, NULL, NULL), crear(2, NULL, NULL)), NULL),
                     crear(8, crear(13, NULL, NULL), crear(4, NULL, crear(1, NULL, NULL))));
    do {
        system("cls");
        printf("=== PRACTICA 2: ARBOLES ===\n1. Ejercicio 1\n2. Ejercicio 2\n3. Salir\n");
        leerEntero("Opcion: ");
        op = entero;
        switch (op) {
            case 1:
                do {
                    system("cls");
                    printf("=== EJERCICIO 1 ===\n1. Cargar arbol de la practica\n2. Insertar un valor\n3. Volver\n");
                    leerEntero("Opcion: ");
                    sub = entero;
                    system("cls");
                    switch (sub) {
                        case 1:
                            raiz1 = NULL;
                            for (i = 0; i < 9; i++) insertar(claves[i]);
                            break;
                        case 2:
                            leerEntero("Valor: ");
                            insertar(entero);
                            break;
                    }
                    if (sub == 1 || sub == 2) {
                        nInorden = 0;
                        guardarInorden(raiz1);
                        printf("Inorden:");
                        for (i = 0; i < nInorden; i++) printf(" %d", resInorden[i]);
                        resAltura = 0;
                        altura(raiz1, 1);
                        printf("\nAltura: %d\n", resAltura);
                        system("pause");
                    }
                } while (sub != 3);
                break;
            case 2:
                do {
                    system("cls");
                    printf("=== EJERCICIO 2 ===\n1. Pruebas de camino y hojas\n2. Mi objetivo\n3. Volver\n");
                    leerEntero("Opcion: ");
                    sub = entero;
                    system("cls");
                    switch (sub) {
                        case 1:
                            for (i = 0; i < 6; i++) {
                                resCamino = 0;
                                existeCamino(raiz2, objetivos[i]);
                                printf("Suma %d -> %d\n", objetivos[i], resCamino);
                            }
                            resHojas = 0;
                            contarHojas(raiz2);
                            printf("Hojas: %d\n", resHojas);
                            system("pause");
                            break;
                        case 2:
                            leerEntero("Suma: ");
                            resCamino = 0;
                            existeCamino(raiz2, entero);
                            printf(resCamino ? "Si hay camino\n" : "No hay camino\n");
                            system("pause");
                            break;
                    }
                } while (sub != 3);
                break;
        }
    } while (op != 3);
    return 0;
}

void leerEntero(char mensaje[]) {
    int ok, c;
    do {
        printf("%s", mensaje);
        ok = scanf("%d", &entero);
        while ((c = getchar()) != '\n' && c != EOF);
    } while (ok != 1);
}

Nodo *crear(int valor, Nodo *izq, Nodo *der) {
    Nodo *n = (Nodo *) malloc(sizeof(Nodo));
    n->valor = valor;
    n->izq = izq;
    n->der = der;
    return n;
}

void insertar(int valor) {
    if (raiz1 == NULL) raiz1 = crear(valor, NULL, NULL);
    else insertarEn(raiz1, valor);
}

void insertarEn(Nodo *a, int valor) {
    if (valor == a->valor) return;
    if (valor < a->valor) {
        if (a->izq == NULL) a->izq = crear(valor, NULL, NULL);
        else insertarEn(a->izq, valor);
    } else {
        if (a->der == NULL) a->der = crear(valor, NULL, NULL);
        else insertarEn(a->der, valor);
    }
}

void altura(Nodo *a, int nivel) {
    if (a == NULL) return;
    if (nivel > resAltura) resAltura = nivel;
    altura(a->izq, nivel + 1);
    altura(a->der, nivel + 1);
}

void guardarInorden(Nodo *a) {
    if (a == NULL) return;
    guardarInorden(a->izq);
    if (nInorden < 50) resInorden[nInorden++] = a->valor;
    guardarInorden(a->der);
}

void existeCamino(Nodo *a, int objetivo) {
    if (a == NULL) return;
    if (a->izq == NULL && a->der == NULL) {
        if (a->valor == objetivo) resCamino = 1;
        return;
    }
    existeCamino(a->izq, objetivo - a->valor);
    existeCamino(a->der, objetivo - a->valor);
}

void contarHojas(Nodo *a) {
    if (a == NULL) return;
    if (a->izq == NULL && a->der == NULL) resHojas++;
    contarHojas(a->izq);
    contarHojas(a->der);
}
