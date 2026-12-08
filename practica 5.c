#include<stdio.h>

#define FILAS 5
#define COLS  8

//XAVIER PEÑALOZA

int contarIslas(char mapa[FILAS][COLS + 1]);
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c);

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

int contarIslas(char mapa[FILAS][COLS + 1]) {
   
    int total = 0;

    for (int f = 0; f < FILAS; f++) {

        for (int c = 0; c < COLS; c++) {

            if (mapa[f][c] == '#') {
                total++;
                hundirIsla(mapa, f, c);
            }
        }
    }

    return total;
}

void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return;
    }

    mapa[f][c] = '.';

    hundirIsla(mapa, f - 1, c); // arriba 
    hundirIsla(mapa, f + 1, c); // abajo 
    hundirIsla(mapa, f, c - 1); // izquierda 
    hundirIsla(mapa, f, c + 1); // derecha

}

/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base:      El caso base es que sobrepase los limites y sea diferente  a # osea haya un .
 * Caso recursivo: Es que en la casilla a hundir haya un # y hay que reemplazar con.
 */