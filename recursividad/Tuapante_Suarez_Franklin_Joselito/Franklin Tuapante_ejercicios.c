//Franklin Tuapante
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define FILAS 5
#define COLS 8

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      Cuando inicio >= fin (los punteros se encuentran o se cruzan),
 *                 todos los caracteres validos coincidieron y retorna 1.
 *                 Tambien retorna 0 si dos letras validas son distintas.
 * Caso recursivo: Si el caracter en inicio o fin no es letra, se mueve ese puntero
 *                 recursivamente para ignorarlo. Si son letras iguales, se avanza
 *                 inicio y se retrocede fin simultaneamente.
 */
int esPalindromo(const char *inicio, const char *fin) {
    if (inicio >= fin) {
        return 1;
    }

    // Caso recursivo 1: ignorar caracteres no alfabeticos por la izquierda
    if (!isalpha((unsigned char)*inicio)) {
        return esPalindromo(inicio + 1, fin);
    }

    // Caso recursivo 2: ignorar caracteres no alfabeticos por la derecha
    if (!isalpha((unsigned char)*fin)) {
        return esPalindromo(inicio, fin - 1);
    }

    // Comparacion mayusculas/minusculas
    if (tolower((unsigned char)*inicio) != tolower((unsigned char)*fin)) {
        return 0;
    }

    // Caso recursivo 3: ambos caracteres coinciden
    return esPalindromo(inicio + 1, fin - 1);
}

void probar(const char *texto, int esperado) {
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

/*
 * Ejercicio 2: Hundir isla (Flood Fill recursivo)
 * Caso base:      Si (f, c) esta fuera de los limites o mapa[f][c] != '#', retorna.
 * Caso recursivo: Marca mapa[f][c] = '.' y llama recursivamente en las 4 direcciones
 *                 (arriba, abajo, izquierda, derecha).
 */
 
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    // Caso base: fuera del mapa o no es tierra ('#')
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return;
    }

    // Hundir la celda actual
    mapa[f][c] = '.';

    // Caso recursivo: explorar las 4 direcciones ortogonales
    hundirIsla(mapa, f - 1, c); // Arriba
    hundirIsla(mapa, f + 1, c); // Abajo
    hundirIsla(mapa, f, c - 1); // Izquierda
    hundirIsla(mapa, f, c + 1); // Derecha
}

/*
 * Bonus: tamanoIsla
 * Funciona igual que hundirIsla, pero retorna 1 + la suma de celdas conectadas.
 */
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

int contarIslas(char mapa[FILAS][COLS + 1], int *maxTamano) {
    int islas = 0;
    *maxTamano = 0;

    for (int f = 0; f < FILAS; f++) {
        for (int c = 0; c < COLS; c++) {
            if (mapa[f][c] == '#') {
                islas++;
                // Usamos tamanoIsla que ademas de contar celdas, hunde la isla
                int tam = tamanoIsla(mapa, f, c);
                if (tam > *maxTamano) {
                    *maxTamano = tam;
                }
            }
        }
    }
    return islas;
}

int main(void) {
    int op;

    do {
        printf("\n--- MENU ---\n");
        printf("1. Ejercicio 1 (Palindromo)\n");
        printf("2. Ejercicio 2 (Contar Islas)\n");
        printf("3. Salir\n");
        printf("Opcion: ");
        scanf("%d", &op);

        switch (op) {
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
                int maxIsla = 0;
                int islas = contarIslas(mapa, &maxIsla);
                printf("Islas encontradas: %d (esperado 5)  %s\n", islas,
                       islas == 5 ? "OK" : "FALLO");
                printf("Isla mas grande:   %d (esperado 4)  %s\n", maxIsla,
                       maxIsla == 4 ? "OK" : "FALLO");
                break;
            }

            case 3:
                printf("Saliendo\n");
                break;

            default:
                printf("Opcion no valida\n");
        }
    } while (op != 3);

    return 0;
}