#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define FILAS 5
#define COLS  8

//JUAN DIEGO MEJIA
//8-12-2026

int esPalindromo(const char *ini, const char *fin);
int probar(const char *texto);
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c);
int contarIslas(char mapa[FILAS][COLS + 1]);
void ejercicio1(void);
void ejercicio2(void);

int main(void) {
    int op;

    do {
        system("cls");
        printf("1. Ejercicio 1: Palindromo\n");
        printf("2. Ejercicio 2: Contar islas\n");
        printf("3. Salir\n");
        printf("Opcion: ");
		scanf("%d", &op);

        system("cls");

        switch (op) {
            case 1:
                ejercicio1();
                break;
            case 2:
                ejercicio2();
                break;
            case 3:
                printf("Adios\n");
                break;
            default:
                printf("Opcion no valida\n");
        }

        system("pause");
    } while (op != 3);

    return 0;
}

int esPalindromo(const char *ini, const char *fin) {
    if (ini >= fin) return 1;
    if (!isalpha(*ini)) return esPalindromo(ini + 1, fin);
    if (!isalpha(*fin)) return esPalindromo(ini, fin - 1);
    if (tolower(*ini) != tolower(*fin)) return 0;
    return esPalindromo(ini + 1, fin - 1);
}

int probar(const char *texto) {
    return esPalindromo(texto, texto + strlen(texto) - 1);
}

void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') return;

    mapa[f][c] = '.';
    hundirIsla(mapa, f - 1, c);
    hundirIsla(mapa, f + 1, c);
    hundirIsla(mapa, f, c - 1);
    hundirIsla(mapa, f, c + 1);
}

int contarIslas(char mapa[FILAS][COLS + 1]) {
    int f, c, islas = 0;

    for (f = 0; f < FILAS; f++)
        for (c = 0; c < COLS; c++)
            if (mapa[f][c] == '#') {
                islas++;
                hundirIsla(mapa, f, c);
            }

    return islas;
}

void ejercicio1(void) {
    printf("Anita lava la tina: %d (esperado 1)\n", probar("Anita lava la tina"));
    printf("Yo hago yoga hoy: %d (esperado 1)\n", probar("Yo hago yoga hoy"));
    printf("Hola mundo: %d (esperado 0)\n", probar("Hola mundo"));
}

void ejercicio2(void) {
    char mapa[FILAS][COLS + 1] = {
        "##..#...",
        "#...#..#",
        "..#....#",
        "..#..#..",
        ".....###"
    };
    printf("Islas encontradas: %d (esperado 5)\n", contarIslas(mapa));
}