
#include <stdio.h>

#define FILAS 5
#define COLS  8

/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua.
 *
 * Caso base: if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#')
 * Caso recursivo: hundirIsla(mapa, f + 1, c); hundirIsla(mapa, f - 1, c); hundirIsla(mapa, f, c + 1); hundirIsla(mapa, f, c - 1);
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {

    // Caso base
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return;
    }

    // Hundir la tierra
    mapa[f][c] = '.';

    // Caso recursivo
    hundirIsla(mapa, f + 1, c);
    hundirIsla(mapa, f - 1, c);
    hundirIsla(mapa, f, c + 1);
    hundirIsla(mapa, f, c - 1);
}

/* contarIslas: recorre el mapa */
int contarIslas(char mapa[FILAS][COLS + 1]) {

    int contador = 0;

    for (int f = 0; f < FILAS; f++) {
        for (int c = 0; c < COLS; c++) {

            if (mapa[f][c] == '#') {
                contador++;
                hundirIsla(mapa, f, c);
            }
        }
    }

    return contador;
}

/* ---------- No modifiques lo de abajo ---------- */
int main(void) {
    char mapa[FILAS][COLS + 1] = {
        "##..#...",
        "#...#..#",
        "..#....#",
        "..#..#..",
        ".....###"
    };

    int islas = contarIslas(mapa);

    printf("Islas encontradas: %d (esperado 5)  %s\n", islas,
           islas == 5 ? "OK" : "FALLO");

    return 0;
}
