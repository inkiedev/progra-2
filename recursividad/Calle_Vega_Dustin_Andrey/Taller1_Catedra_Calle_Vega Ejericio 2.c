#include <stdio.h>

#define FILAS 5
#define COLS  8   /* cada fila tiene 8 caracteres (+1 para el '\0') */

//EJERCICIO 2. NOMBRE: CALLE VEGA DUSTIN ANDREY
//FECHA: 08/12/2026

/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base:      (El caso base es cuando la celda analizada esta fuera de los limites o es '.')
 * Caso recursivo: (Si la celda analizada es # y esta dentro de los limites)
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
   if (f<0 || c<0 || f>4 || c>7){//caso base: Fuera de los limites
   		return;
   }
   if (mapa[f][c] == '.') return; //caso base: La casilla es agua
   
   if (mapa[f][c] == '#'){
   		mapa[f][c] = '.';
   		hundirIsla(mapa, f+1,c);
   		hundirIsla(mapa, f-1,c);
   		hundirIsla(mapa, f,c+1);
   		hundirIsla(mapa, f,c-1);
   }
	
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char mapa[FILAS][COLS + 1]) {
    int cuenta = 0;
    for (int i = 0; i<FILAS; i++){
    	for (int j = 0; j<COLS; j++){
    		if (mapa[i][j] == '#'){
    			cuenta++;
    			hundirIsla(mapa, i, j);
			}
		}
	}
    return cuenta;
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
    printf("EJERCICIO 2: HUNDIR ISLAS\n\n");
    printf("Islas encontradas: %d (esperado 5)  %s\n", islas,
           islas == 5 ? "OK" : "FALLO");
    return 0;
}
