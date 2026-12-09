//Nombre: Leonardo Franco Solis Ulloa

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define FILAS 5
#define COLS 8



// EJERCICIO 1: Palindromo con punteros
/*
Caso base: cuando los punteros se encuentran o se cruzan.
Caso recursivo: comparar los caracteres y avanzar hacia el centro.
*/
int esPalindromo(const char *ini, const char *fin) {

	//Caso base
    if (ini >= fin) {
        return 1;
    }

    if (!isalpha((unsigned char)*ini)) {
        return esPalindromo(ini + 1, fin);
    }

    if (!isalpha((unsigned char)*fin)) {
        return esPalindromo(ini, fin - 1);
    }

    if (tolower((unsigned char)*ini) != tolower((unsigned char)*fin)) {
        return 0;
    }
	
	//Caso recursivo
    return esPalindromo(ini + 1, fin - 1);
}


// EJERCICIO 2: Contar islas

/*
Caso base: cuando se sale del mapa o la celda no es tierra.
Caso recursivo: cambiar la tierra por agua y revisar sus 4 lados.
*/
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {

	//Caso base
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS) {
        return;
    }

    if (mapa[f][c] != '#') {
        return;
    }

    mapa[f][c] = '.';

	// Llamadas Recursivas( 4 direcciones) 
    hundirIsla(mapa, f - 1, c);
    hundirIsla(mapa, f + 1, c);
    hundirIsla(mapa, f, c - 1);
    hundirIsla(mapa, f, c + 1);
}


// Funcion para contar las islas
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


// Un solo menú par ambs ejercicios
int main(void) {

    printf("EJERCICIO 1: PALINDROMO\n");

    const char *texto1 = "Anita lava la tina";
    const char *texto2 = "Yo hago yoga hoy";
    const char *texto3 = "Hola mundo";

    printf("Anita lava la tina: %d\n",
           esPalindromo(texto1, texto1 + strlen(texto1) - 1));

    printf("Yo hago yoga hoy: %d\n",
           esPalindromo(texto2, texto2 + strlen(texto2) - 1));

    printf("Hola mundo: %d\n",
           esPalindromo(texto3, texto3 + strlen(texto3) - 1));


    printf("\nEJERCICIO 2: CONTAR ISLAS\n");

    char mapa[FILAS][COLS + 1] = {
        "##..#...",
        "#...#..#",
        "..#....#",
        "..#..#..",
        ".....###"
    };

    int resultado = contarIslas(mapa);

    printf("Islas encontradas: %d (esperado 5) %s\n",
           resultado, resultado == 5 ? "OK" : "FALLO");

    return 0;
}
