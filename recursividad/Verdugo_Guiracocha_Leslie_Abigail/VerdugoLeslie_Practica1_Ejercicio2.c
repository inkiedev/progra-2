#include <stdio.h>

#define FILAS 5
#define COLS  8   /* cada fila tiene 8 caracteres (+1 para el '\0') */

/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base:      cuando la posicion es fuera del mapa o que no sea un asterisco
 * Caso recursivo: cuando encuentra (#)tierra la convierte en (.)agua 
 					y llama recursivameente a las 4 direcciones
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    /* TODO: escribe tu solucion aqui */
    if(f < 0 || f > FILAS || c < 0 || c >= COLS || mapa[f][c] != '#'){
    	return;
	}
	
	mapa[f][c] = '.';
	
	hundirIsla(mapa, f - 1, c);
	hundirIsla(mapa, f + 1, c);
	hundirIsla(mapa, f, c - 1);
	hundirIsla(mapa, f,c + 1);
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char mapa[FILAS][COLS + 1]) {
    /* TODO: escribe tu solucion aqui */
    
    int contador = 0;
    
    for(int f = 0; f < FILAS; f++){
    	for(int c = 0; c < COLS; c++){
    		
    		if(mapa[f][c] == '#'){
    			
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
