#include <stdio.h>

// Nombre: David Leonel Hurtado Calle
// Fecha: 08/12/2026

#define FILAS 5
#define COLS  8   /* cada fila tiene 8 caracteres (+1 para el '\0') */

/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base:      Si las coordenadas (f, c) se salen de los límites del mapa o si la celda actual no es tierra (mapa[f][c] != '#'), la función termina y retorna.
 * Caso recursivo: Si la celda actual es tierra ('#'), se convierte en agua ('.') y se llama recursivamente a hundirIsla en las 4 direcciones adyacentes: arriba (f - 1), abajo (f + 1), izquierda (c - 1) y derecha (c + 1).
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    // Caso base: fuera de los límites o es agua ('.')
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return;
    }

    // Marcar la celda actual como visitada ("hundirla")
    mapa[f][c] = '.';

    // Caso recursivo: explorar en las 4 direcciones (no diagonales)
    hundirIsla(mapa, f - 1, c); // Arriba
    hundirIsla(mapa, f + 1, c); // Abajo
    hundirIsla(mapa, f, c - 1); // Izquierda
    hundirIsla(mapa, f, c + 1); // Derecha
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char mapa[FILAS][COLS + 1]) {
    int contador = 0;
    int f, c; // Declaradas afuera para evitar errores en versiones antiguas de Dev-C++

    for (f = 0; f < FILAS; f++) {
        for (c = 0; c < COLS; c++) {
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