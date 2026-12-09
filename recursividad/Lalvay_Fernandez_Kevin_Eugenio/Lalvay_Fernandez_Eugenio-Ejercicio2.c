#include <stdio.h>

#define FILAS 5
#define COLS  8   /* cada fila tiene 8 caracteres (+1 para el '\0') */

/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base: La celda (f, c) está fuera de los límites del mapa o su valor no es '#' (es agua '.').
 * Caso recursivo: La celda es '#', se cambia a '.' y se llama recursivamente en las 4 direcciones (arriba, abajo, izquierda, derecha).
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    /* Caso base: fuera de límites o no es tierra */
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return;
    }

    /* Hundimos la porción de tierra actual */
    mapa[f][c] = '.';

    /* Caso recursivo: explorar las 4 direcciones adyacentes */
    hundirIsla(mapa, f - 1, c); /* Arriba */
    hundirIsla(mapa, f + 1, c); /* Abajo */
    hundirIsla(mapa, f, c - 1); /* Izquierda */
    hundirIsla(mapa, f, c + 1); /* Derecha */
}

/* Bonus: devuelve cuántas celdas '#' forman la isla que contiene (f, c) y la hunde */
int tamanoIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    /* Caso base */
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return 0;
    }

    /* Marcamos como visitada */
    mapa[f][c] = '.';

    /* Sumamos 1 (esta celda) + el tamaño de las 4 direcciones */
    return 1 
         + tamanoIsla(mapa, f - 1, c)
         + tamanoIsla(mapa, f + 1, c)
         + tamanoIsla(mapa, f, c - 1)
         + tamanoIsla(mapa, f, c + 1);
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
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
    printf("Islas encontradas: %d (esperado 5) %s\n", islas, islas == 5 ? "OK" : "FALLO");
    return 0;
}
