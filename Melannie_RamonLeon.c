#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base: si ini >= fin (los punteros se cruzan, devuelve 1) o si las letras son distintas (devuelve 0)
 * Caso recursivo: si algun caracter no es letra, se avanza ini o retrocede fin,
    si son letras iguales se avanza ini + 1 y retrocede fin - 1
 */
int esPalindromo(const char *ini, const char *fin) {
    // si ya se recorrio todo el texto sin encontrar diferencias, es palindromo
    if (ini >= fin) {
    	return 1;
	}
	// si ini no es una letra, se avanza al siguiente caracter
    if(!isalpha(*ini)) {
    	return esPalindromo(ini + 1, fin);
	}
	//si fin no es una letra, se retrocede un caracter
    if(!isalpha(*fin)) {
    	return esPalindromo(ini, fin - 1);	
	}
	// si las letras son diferentes, no es palindromo
	if (tolower(*ini) != tolower(*fin)) {
    	return 0;
	}
	
	return esPalindromo(ini + 1, fin - 1);
}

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
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base: Si f o c esta fuera de los limites o si mapa[f][c] != '#', retorna sin hacer nada
 * Caso recursivo: Convierte mapa[f][c] en '.' y llama a hundirIsla en las 4 direcciones (arriba, abajo, izquierda, derecha)
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
	// si esta fuera de los limites o no es tierra, se detiene
	if (f<0 || f>= FILAS || c<0 || c>= COLS || mapa[f][c] != '#') {
		return;
	} else {
		// si es tierra, se hunde la celda actual y se verifica las 4 celdas vecinas
		mapa[f][c] = '.';
		hundirIsla(mapa, f - 1, c);
		hundirIsla(mapa, f + 1, c);
		hundirIsla(mapa, f, c - 1);
		hundirIsla(mapa, f, c + 1);
	}
}

int contarIslas(char mapa[FILAS][COLS + 1]) {
	int total = 0;
	
	for(int f = 0; f<FILAS; f++) {
		for(int c = 0; c<COLS; c++) {
			if(mapa[f][c] == '#') {
				total++;
				hundirIsla(mapa, f, c);
			}
		}
	}
    
	return total;
}


int main(void) {
	int opcion;
	do {
		printf("---- MENU ----\n");
		printf("1. Palindromo.\n");
		printf("2. Contar islas.\n");
		printf("Opcion:");
		scanf("%d", &opcion);
		
		switch(opcion) {
			case 1:
				probar("Anita lava la tina", 1);
			    probar("Yo hago yoga hoy", 1);
			    probar("Hola mundo", 0);
				break;
			case 2: {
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
				break;
			}
			case 3:
				printf("\nSaliendo del programa...");
				break;
			default:
				printf("\nOpcion invalida.\n");
				break;
		}
	    	
	} while(opcion != 3);
	
    return 0;
}
