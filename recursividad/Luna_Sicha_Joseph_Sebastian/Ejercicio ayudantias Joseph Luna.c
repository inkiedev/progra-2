#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define FILAS 5
#define COLS 8

//Joseph Sebastian Luna 

/* =========================================================
 * EJERCICIO 1: PALINDROMO CON PUNTEROS
 * ========================================================= */

/*
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. SIN bucles (for/while).
 *
 * Caso base:
 *   1. Si ini >= fin, los punteros se cruzaron o llegaron al centro -> retorna 1.
 *   2. Si ambos caracteres son letras distintas -> retorna 0.
 *
 * Caso recursivo:
 *   - Si *ini no es letra, avanzar ini (ini + 1).
 *   - Si *fin no es letra, retroceder fin (fin - 1).
 *   - Si ambas letras coinciden (en minuscula), evaluar (ini + 1, fin - 1).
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
    printf("%-22s %d (esperado %d) %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "ERROR");
}

/* =========================================================
 * EJERCICIO 2: CONTAR ISLAS (Y BONUS TAMANO DE ISLA)
 * ========================================================= */

/*
 * Caso base: fuera de los limites del mapa o la celda no es tierra ('#').
 * Caso recursivo: marca la celda como agua ('.') y explora arriba, abajo,
 * izquierda y derecha.
 */
void hundirIsla(char mapa[FILAS][COLS], int f, int c) {
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return;
    }

    mapa[f][c] = '.';

    hundirIsla(mapa, f - 1, c);
    hundirIsla(mapa, f + 1, c);
    hundirIsla(mapa, f, c - 1);
    hundirIsla(mapa, f, c + 1);
}

int tamanoIsla(char mapa[FILAS][COLS], int f, int c) {
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return 0;
    }

    mapa[f][c] = '.';

    return 1
         + tamanoIsla(mapa, f - 1, c)
         + tamanoIsla(mapa, f + 1, c)
         + tamanoIsla(mapa, f, c - 1)
         + tamanoIsla(mapa, f, c + 1);
}

int contarIslas(char mapa[FILAS][COLS]) {
    int islas = 0;

    for (int f = 0; f < FILAS; f++) {
        for (int c = 0; c < COLS; c++) {
            if (mapa[f][c] == '#') {
                islas++;
                int celdas = tamanoIsla(mapa, f, c);
                printf("  -> Isla %d en (%d, %d): %d celda(s)\n", islas, f, c, celdas);
            }
        }
    }

    return islas;
}


void limpiarBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

int main() {
    int opcion;

    do {
       	printf("====== MENU ======\n");
        printf("1. Ejercicio 1: Pruebas de palindromo\n");
        printf("2. Ejercicio 1: Probar frase personalizada\n");
        printf("3. Ejercicio 2: Contar islas (y tamano)\n");
        printf("0. Salir\n");
        printf("Selecciona una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            limpiarBuffer();
            opcion = -1;
        } else {
            limpiarBuffer();
        }

        printf("\n");

        switch (opcion) {
            case 1:
                printf("--- Pruebas Ejercicio 1 ---\n");
                probarPalindromo("Anita lava la tina", 1);
                probarPalindromo("Yo hago yoga hoy", 1);
                probarPalindromo("Hola mundo", 0);
                break;

            case 2: {
                char frase[200];
                printf("Escribe una frase: ");
                if (fgets(frase, sizeof(frase), stdin) != NULL) {
                    frase[strcspn(frase, "\n")] = '\0';
                    int res = (strlen(frase) == 0)
                              ? 1
                              : esPalindromo(frase, frase + strlen(frase) - 1);
                    printf("Resultado: %d (%s)\n",
                           res, res ? "Es palindromo" : "No es palindromo");
                }
                break;
            }

            case 3: {
              
                char mapa[FILAS][COLS] = {
                    {'#', '#', '.', '.', '#', '.', '.', '#'},
                    {'#', '.', '.', '.', '#', '.', '.', '#'},
                    {'.', '.', '#', '.', '.', '.', '.', '#'},
                    {'.', '.', '#', '.', '.', '#', '.', '.'},
                    {'.', '.', '.', '.', '.', '#', '#', '#'}
                };

                printf("--- Pruebas Ejercicio 2 ---\n");
                int total = contarIslas(mapa);
                printf("Total de islas: %d (esperado 5) %s\n",
                       total, total == 5 ? "OK" : "ERROR");
                break;
            }

            case 0:
                printf("Saliendo del programa...\n");
                break;

            default:
                printf("Opcion no valida. Intenta de nuevo.\n");
        }
    } while (opcion != 0);

    return 0;
}