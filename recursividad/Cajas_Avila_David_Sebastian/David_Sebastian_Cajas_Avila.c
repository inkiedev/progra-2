//David Sebastian Cajas Avila


#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define FILAS 5
#define COLS  8 /* cada fila tiene 8 caracteres (+1 para el '\0') */

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base: pasara cuando los punteros se cruzen
 * Caso recursivo: va a ir comparando caracteres
 */
int esPalindromo(const char *ini, const char *fin) {

    // Ignorar espacios
    if (ini <= fin && *ini == ' ') {
        return esPalindromo(ini + 1, fin);
    }

    if (ini <= fin && *fin == ' ') {
        return esPalindromo(ini, fin - 1);
    }

    // Caso base
    if (ini >= fin) {
        return 1;
    }

    // Comparar las letras
    if (tolower((unsigned char)*ini) != tolower((unsigned char)*fin)) {
        return 0;
    }

    // Caso recursivo
    return esPalindromo(ini + 1, fin - 1);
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
 * Caso base: cuando se salga del mapa o que la celda no contenga un #
 * Caso recursivo: se tiene que convertir la celda a . y habra que llamar en las direcciones de arriba, abajo, izquierda y derecha
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {

    // Caso base
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return;
    }
    
    mapa[f][c] = '.';
	
    // Se ven las 4 direcciones
	hundirIsla(mapa, f, c + 1);
	hundirIsla(mapa, f - 1, c);
    hundirIsla(mapa, f, c - 1);
    hundirIsla(mapa, f + 1, c);
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char mapa[FILAS][COLS + 1]) {

    
}


// Pruebas de los dos ejercicios
int main(void) {

    printf("Ejercicio 1: Palindromo con punteros\n");

    probar("Anita lava la tina", 1);
    probar("Yo hago yoga hoy", 1);
    probar("Hola mundo", 0);

    printf("\nEjercicio 2: Contar islas\n");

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

