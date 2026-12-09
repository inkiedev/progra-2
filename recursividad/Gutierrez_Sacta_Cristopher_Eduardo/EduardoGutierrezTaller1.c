#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define FILAS 5
#define COLS  8

//ejercicio1

/*
 * Caso base:
 * Cuando los punteros se encuentran o se cruzan.
 *
 * Caso recursivo:
 * Ignorar caracteres que no son letras, comparar
 * los extremos y avanzar hacia el centro.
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

    int obtenido;

    obtenido = esPalindromo(texto, texto + strlen(texto) - 1);

    printf("%-20s -> %d (esperado %d)  %s\n",
           texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

/* Ejecutar el ejercicio 1 */
void ejercicio1(void) {

    printf("\n------------------------------------\n");
    printf("     EJERCICIO 1: PALINDROMOS\n");
    printf("------------------------------------\n");

    probarPalindromo("Anita lava la tina", 1);
    probarPalindromo("Yo hago yoga hoy", 1);
    probarPalindromo("Hola mundo", 0);
}


//ejercicio2

/*
 * Caso base:
 * Cuando la posicion esta fuera del mapa
 * o cuando la celda no contiene tierra.
 *
 * Caso recursivo:
 * Convertir la tierra en agua y revisar las cuatro
 * direcciones: arriba, abajo, izquierda y derecha.
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {

    if (f < 0 || f >= FILAS || c < 0 || c >= COLS) {
        return;
    }

    if (mapa[f][c] != '#') {
        return;
    }

    mapa[f][c] = '.';

    hundirIsla(mapa, f - 1, c); // Arriba
    hundirIsla(mapa, f + 1, c); // Abajo
    hundirIsla(mapa, f, c - 1); // Izquierda
    hundirIsla(mapa, f, c + 1); // Derecha
}

int contarIslas(char mapa[FILAS][COLS + 1]) {

    int f, c;
    int islas = 0;

    for (f = 0; f < FILAS; f++) {

        for (c = 0; c < COLS; c++) {

            if (mapa[f][c] == '#') {

                islas++;

                hundirIsla(mapa, f, c);
            }
        }
    }

    return islas;
}

void ejercicio2(void) {

    char mapa[FILAS][COLS + 1] = {
        "##..#...",
        "#...#..#",
        "..#....#",
        "..#..#..",
        ".....###"
    };

    int islas;

    printf("\n------------------------------------\n");
    printf("       EJERCICIO 2: CONTAR ISLAS\n");
    printf("------------------------------------\n");

    islas = contarIslas(mapa);

    printf("Islas encontradas: %d (esperado 5)  %s\n",
           islas, islas == 5 ? "OK" : "FALLO");
}


//menu

int main(void) {

    int opcion;

    do {

        printf("\n");
        printf("------------------------------------\n");
        printf("       MENU PRINCIPAL\n");
        printf("------------------------------------\n");
        printf("1. Ejercicio 1 - Palindromos\n");
        printf("2. Ejercicio 2 - Contar islas\n");
        printf("3. Salir\n");
        printf("------------------------------------\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("\nEntrada no valida.\n");
            return 1;
        }

        switch (opcion) {

            case 1:
                ejercicio1();
                break;

            case 2:
                ejercicio2();
                break;

            case 3:
                printf("\nPrograma finalizado.\n");
                break;

            default:
                printf("\nOpcion incorrecta. Intente nuevamente.\n");
        }

    } while (opcion != 3);

    return 0;
}
