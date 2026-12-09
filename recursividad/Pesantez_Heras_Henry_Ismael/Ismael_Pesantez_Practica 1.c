#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define FILAS 5
#define COLS  8 
// Nombre: Henry Ismael Pesantez Heras
/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      Cuando ini >= fin (los punteros se cruzan o llegan al centro),
 *                 retorna 1. Tambien si *ini y *fin son letras distintas, retorna 0.
 * Caso recursivo: Si *ini no es letra, avanza (ini + 1, fin).
 *                 Si *fin no es letra, retrocede (ini, fin - 1).
 *                 Si ambas letras coinciden, avanza ambos extremos (ini + 1, fin - 1).
 */
int esPalindromo(const char *ini, const char *fin) {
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
    return esPalindromo(ini + 1, fin - 1);
}

void probarPalindromo(const char *texto, int esperado) {
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

void ejecutarEjercicio1(){
    printf("\n--- Ejercicio 1: Palindromo con punteros ---\n");
    probarPalindromo("Anita lava la tina", 1);
    probarPalindromo("Yo hago yoga hoy", 1);
    probarPalindromo("Hola mundo", 0);
}

/* Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base:      Si (f, c) esta fuera de los limites del mapa o la celda
 *                 no es '#', retorna sin hacer nada.
 * Caso recursivo: Marca la celda actual como '.' (agua) y llama a hundirIsla
 *                 en las 4 direcciones (arriba, abajo, izquierda, derecha).
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return;
    }
    mapa[f][c] = '.';
    hundirIsla(mapa, f - 1, c); //arriba 
    hundirIsla(mapa, f + 1, c); //abajo
    hundirIsla(mapa, f, c - 1); //izquierda
    hundirIsla(mapa, f, c + 1); //derecha
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char mapa[FILAS][COLS + 1]) {
    int f, c;
    int total = 0;

    for (f = 0; f < FILAS; f++) {
        for (c = 0; c < COLS; c++) {
            if (mapa[f][c] == '#') {
                total++;
                hundirIsla(mapa, f, c);
            }
        }
    }
    return total;
}

//Bonus: hunde la isla y devuelve cuantas celdas la conforman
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

void ejecutarEjercicio2(){
    int f, c, tam, maxTam = 0;
    int islas;

    char mapa1[FILAS][COLS + 1] = {
        "##..#...",
        "#...#..#",
        "..#....#",
        "..#..#..",
        ".....###"
    };

    //Copia del mapa para calcular el bonus 
    char mapa2[FILAS][COLS + 1] = {
        "##..#...",
        "#...#..#",
        "..#....#",
        "..#..#..",
        ".....###"
    };

    printf("\n--- Ejercicio 2: Contar islas ---\n");
    islas = contarIslas(mapa1);
    printf("Islas encontradas: %d (esperado 5)  %s\n", islas,
           islas == 5 ? "OK" : "FALLO");

    for (f = 0; f < FILAS; f++) {
        for (c = 0; c < COLS; c++) {
            if (mapa2[f][c] == '#') {
                tam = tamanoIsla(mapa2, f, c);
                if (tam > maxTam) {
                    maxTam = tam;
                }
            }
        }
    }
    printf("Isla mas grande (Bonus): %d (esperado 4)  %s\n", maxTam,
           maxTam == 4 ? "OK" : "FALLO");
}

//Menu Principal
int main(void) {
    int opcion;

    do {
        printf("\n=====MENU DE EJERCICIOS=====\n");
        printf("1. Ejercicio 1: Palindromo con punteros\n");
        printf("2. Ejercicio 2: Contar islas\n");
        printf("3. Salir\n");
        printf("Elige una opcion: ");
        if (scanf("%d", &opcion) != 1) { 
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
            case 3:
                printf("Saliendo del programa...\n");
                break;
            default:
                printf("Opcion invalida, intenta de nuevo\n");
        }
    } while (opcion != 3);

    return 0;
}