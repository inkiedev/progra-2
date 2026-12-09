/*
 * Practica 1: Recursividad
 * Nombre: Bryam George Martinez Alava
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base: cuando los punteros se cruzan, ya revisaste todo y es palindromo.
 * Caso recursivo: si el caracter no es letra lo salto, y si son letras las comparo.
 */
int esPalindromo(const char *izq, const char *der) {

    if (izq >= der) {
        return 1;
    }

    if (!isalpha((unsigned char) *izq)) {
        return esPalindromo(izq + 1, der);
    }

    if (!isalpha((unsigned char) *der)) {
        return esPalindromo(izq, der - 1);
    }

    if (tolower((unsigned char) *izq) != tolower((unsigned char) *der)) {
        return 0;
    }

    return esPalindromo(izq + 1, der - 1);
}

/* ---------- No modifiques lo de abajo ---------- */
void probar(const char *texto, int esperado) {
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}


#define FILAS 5
#define COLS  8   /* cada fila tiene 8 caracteres (+1 para el '\0') */

/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (fila, col).
 * Caso base: la celda esta fuera del tablero o no es '#'.
 * Caso recursivo: la hundo y me llamo en las 4 direcciones.
 */
void hundirIsla(char tablero[FILAS][COLS + 1], int fila, int col) {

    if (fila < 0 || fila >= FILAS || col < 0 || col >= COLS) {
        return;
    }

    if (tablero[fila][col] != '#') {
        return;
    }

    tablero[fila][col] = '.';

    hundirIsla(tablero, fila - 1, col);
    hundirIsla(tablero, fila + 1, col);
    hundirIsla(tablero, fila, col - 1);
    hundirIsla(tablero, fila, col + 1);
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char tablero[FILAS][COLS + 1]) {
    int r, k;
    int total = 0;

    for (r = 0; r < FILAS; r++) {
        for (k = 0; k < COLS; k++) {
            if (tablero[r][k] == '#') {
                total = total + 1;
                hundirIsla(tablero, r, k);
            }
        }
    }

    return total;
}

/* Bonus: tamanoIsla devuelve cuantas celdas tiene la isla que contiene (fila, col) */
int tamanoIsla(char tablero[FILAS][COLS + 1], int fila, int col) {

    if (fila < 0 || fila >= FILAS || col < 0 || col >= COLS) {
        return 0;
    }

    if (tablero[fila][col] != '#') {
        return 0;
    }

    tablero[fila][col] = '.';

    return 1 + tamanoIsla(tablero, fila - 1, col) + tamanoIsla(tablero, fila + 1, col) + tamanoIsla(tablero, fila, col - 1) + tamanoIsla(tablero, fila, col + 1);
}

/* ---------- No modifiques lo de abajo ---------- */
int main(void) {

    printf("=== Ejercicio 1: Palindromo ===\n");
    probar("Anita lava la tina", 1);
    probar("Yo hago yoga hoy", 1);
    probar("Hola mundo", 0);

    printf("\n");

    printf("=== Ejercicio 2: Contar islas ===\n");

    char mapa[FILAS][COLS + 1] = {
        "##..#...",
        "#...#..#",
        "..#....#",
        "..#..#..",
        ".....###"
    };

    char mapaCopia[FILAS][COLS + 1];
    int i;
    for (i = 0; i < FILAS; i++) {
        strcpy(mapaCopia[i], mapa[i]);
    }

    int islas = contarIslas(mapa);
    printf("Islas encontradas: %d (esperado 5)  %s\n", islas,
           islas == 5 ? "OK" : "FALLO");

    int f, c, tam, masGrande = 0;
    for (f = 0; f < FILAS; f++) {
        for (c = 0; c < COLS; c++) {
            if (mapaCopia[f][c] == '#') {
                tam = tamanoIsla(mapaCopia, f, c);
                if (tam > masGrande) {
                    masGrande = tam;
                }
            }
        }
    }
    printf("Isla mas grande: %d (esperado 4)  %s\n", masGrande,
           masGrande == 4 ? "OK" : "FALLO");

    return 0;
}
