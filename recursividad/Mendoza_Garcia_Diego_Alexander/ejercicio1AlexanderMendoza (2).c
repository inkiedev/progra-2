#include <stdio.h>

#define FILAS 5
#define COLS  8   /* cada fila tiene 8 caracteres (+1 para el '\0') */

/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base: detiene cuando la celda actual no es tierra, en este momento, debe parar, en este caso, los limites estan cubiertos
 * Caso recursivo: Si (f, c) es tierra ('#'), la convierte en agua ('.') y llama recursivamente a hundirIsla para sus 4 vecinos (arriba, abajo, izquierda y derecha).
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
   if(mapa[f][c]!='#'){
   		return;
   }
	mapa[f][c]='.';
   
   hundirIsla(mapa, f-1, c);
   hundirIsla(mapa, f+1, c);
   hundirIsla(mapa, f, c-1);
   hundirIsla(mapa, f, c+1);
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char mapa[FILAS][COLS + 1]) {
	int islas=0;
    for(int i=0; i<FILAS; i++){
		for(int j=0; j<COLS; j++){
			if(mapa[i][j]=='#'){
				islas++;
				hundirIsla(mapa, i, j);
			}
		}
	}
    return islas;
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
