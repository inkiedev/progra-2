#include <stdio.h>

#define FILAS 5
#define COLS  8

/*
 * Ejercicio 2: Contar islas
 *
 * Caso base: Si estamos fuera del mapa o encontramos agua,
 *            no hacemos nada.
 *
 * Caso recursivo: Convertimos la tierra en agua y llamamos
 *                 a la función en las 4 direcciones.
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {

    // Caso base
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS ||
        mapa[f][c] == '.') {
        return;
    }

    // Hundir la tierra
    mapa[f][c] = '.';

    // Llamadas recursivas en las 4 direcciones
    hundirIsla(mapa, f - 1, c); // Arriba
    hundirIsla(mapa, f + 1, c); // Abajo
    hundirIsla(mapa, f, c - 1); // Izquierda
    hundirIsla(mapa, f, c + 1); // Derecha
}

/* Contar islas */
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

int main(void) {
    char mapa[FILAS][COLS + 1] = {
        "##..#...",
        "#...#..#",
        "..#....#",
        "..#..#..",
        ".....###"
    };

    int islas = contarIslas(mapa);

    printf("Islas encontradas: %d (esperado 5) %s\n",
           islas, islas == 5 ? "OK" : "FALLO");

    return 0;
}
