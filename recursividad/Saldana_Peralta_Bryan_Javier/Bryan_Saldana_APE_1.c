#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define FILAS 5
#define COLS  8   /* cada fila tiene 8 caracteres (+1 para el '\0') */

/* EJERCICIO 1

 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      Si ini >= fin devuelve 1. Si las letras son distintas devuelve 0.
 * Caso recursivo: Si no es letra avanza el puntero. Si coinciden llama con (ini + 1, fin - 1).
 */
int esPalindromo(const char *ini, const char *fin) {
    /* Caso base: los punteros se cruzaron o llegaron al centro */
    if (ini >= fin) {
        return 1;
    }

    /* Ignora caracteres que no sean letras */
    if (!isalpha((unsigned char)*ini)) {
        return esPalindromo(ini + 1, fin);
    }
    if (!isalpha((unsigned char)*fin)) {
        return esPalindromo(ini, fin - 1);
    }

    /* Caso base: letras distintas */
    if (tolower((unsigned char)*ini) != tolower((unsigned char)*fin)) {
        return 0;
    }

    /* Caso recursivo: compara los siguientes extremos */
    return esPalindromo(ini + 1, fin - 1);
}

void probar(const char *texto, int esperado) {
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

void ejecutarEjercicio1(void) {
    printf("\n--- Ejercicio 1: Palindromo con punteros ---\n");
    probar("Anita lava la tina", 1);
    probar("Yo hago yoga hoy", 1);
    probar("Hola mundo", 0);
}

/* EJERCICIO 2

 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base:      Si (f, c) esta fuera del mapa o no es '#', termina.
 * Caso recursivo: Marca (f, c) como '.' y llama a hundirIsla en las 4 direcciones.
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    /* Caso base: fuera de limites o es agua */
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return;
    }

    /* Marca la celda antes de llamar a las vecinas */
    mapa[f][c] = '.';

    /* Caso recursivo: revisa arriba, abajo, izquierda y derecha */
    hundirIsla(mapa, f - 1, c);
    hundirIsla(mapa, f + 1, c);
    hundirIsla(mapa, f, c - 1);
    hundirIsla(mapa, f, c + 1);
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char mapa[FILAS][COLS + 1]) {
    int islas = 0;
    int f, c;

    for (f = 0; f < FILAS; f++) {
        for (c = 0; c < COLS; c++) {
            /* Si encuentra tierra, suma una isla y la hunde completa */
            if (mapa[f][c] == '#') {
                islas++;
                hundirIsla(mapa, f, c);
            }
        }
    }

    return islas;
}

/* Bonus: devuelve cuantas celdas tiene la isla en (f, c) */
int tamanoIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return 0;
    }

    mapa[f][c] = '.';

    return 1 + tamanoIsla(mapa, f - 1, c)
             + tamanoIsla(mapa, f + 1, c)
             + tamanoIsla(mapa, f, c - 1)
             + tamanoIsla(mapa, f, c + 1);
}

void ejecutarEjercicio2(void) {
    char mapa[FILAS][COLS + 1] = {
        "##..#...",
        "#...#..#",
        "..#....#",
        "..#..#..",
        ".....###"
    };
    char mapaBonus[FILAS][COLS + 1] = {
        "##..#...",
        "#...#..#",
        "..#....#",
        "..#..#..",
        ".....###"
    };
    int islas, maxTam = 0, tam, f, c;

    printf("\n--- Ejercicio 2: Contar islas ---\n");
    islas = contarIslas(mapa);
    printf("Islas encontradas: %d (esperado 5)  %s\n", islas,
           islas == 5 ? "OK" : "FALLO");

    /* Busca la isla mas grande usando una copia del mapa */
    for (f = 0; f < FILAS; f++) {
        for (c = 0; c < COLS; c++) {
            if (mapaBonus[f][c] == '#') {
                tam = tamanoIsla(mapaBonus, f, c);
                if (tam > maxTam) {
                    maxTam = tam;
                }
            }
        }
    }
    printf("Isla mas grande:   %d (esperado 4)  %s\n", maxTam,
           maxTam == 4 ? "OK" : "FALLO");
}


int main() {
    int opcion;

    do {
        printf("\n====== MENU ======\n");
        printf("1. Ejercicio 1: Palindromo con punteros\n");
        printf("2. Ejercicio 2: Contar islas\n");
        printf("0. Salir\n");
        printf("Elige una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            /* Limpia el buffer si se ingresa texto */
            while (getchar() != '\n');
            opcion = -1;
        }

        switch (opcion) {
            case 1:
                ejecutarEjercicio1();
                break;
            case 2:
                ejecutarEjercicio2();
                break;
            case 0:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opcion no valida.\n");
        }
    } while (opcion != 0);

    return 0;
}