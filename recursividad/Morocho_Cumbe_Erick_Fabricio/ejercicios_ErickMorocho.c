#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define FILAS 5
#define COLS  8   /* cada fila tiene 8 caracteres (+1 para el '\0') */

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      (cuando inicio supera a fin acaba las llamadas)
 * Caso recursivo: (llama por primera vez, vualve a llamar comparando ini+1 y fin-1)
 */
int esPalindromo(const char *ini, const char *fin) {

    if(ini >= fin){
        return 1;
    }

    if(!isalpha((unsigned char)*ini)){
        return esPalindromo(ini+1, fin);
    }

    if(!isalpha((unsigned char)*fin)){
        return esPalindromo(ini, fin-1);
    }

    if(tolower((unsigned char)*ini) != tolower((unsigned char)*fin)){
        return 0;
    }

    return esPalindromo(ini+1, fin-1);
}

/* ---------- No modifiques lo de abajo ---------- */
void probar(const char *texto, int esperado) {
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base:      (cuando la posicion (f,c) esta fuera de los limites del mapa o cuando la posicion no contiene tierra ('#'))
 * Caso recursivo: (si la posicion contiene tierra ('#'), la convertimos en agua ('.') y llamamos recursivamente a la funcion para comprobar las cuatro posiciones vecinas)
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    if(f<0 || f>= FILAS || c<0 || c>=COLS || mapa[f][c]!='#'){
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
    for(int f=0; f<FILAS; f++){
    	for(int c=0; c<COLS; c++){
    		if(mapa[f][c]=='#'){
    			islas++;
    			hundirIsla(mapa, f, c);
			}
		}
	}
    return islas;
}

int main(void) {
    probar("Anita lava la tina", 1);
    probar("Yo hago yoga hoy", 1);
    probar("Hola mundo", 0);
    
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
