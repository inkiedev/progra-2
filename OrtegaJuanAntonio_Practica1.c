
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
 * Caso base:      (Cuando los punteros se cruzan o llegan a la misma posición
 * significa que todos los caracteres comparados coinciden. Devuelve 1)
 * Caso recursivo: (Ignorar los caracteres que no sean letras usando isalpha().
 * Convertir las letras a minusculas con tolower(). Si coinciden, avanzar ini y retroceder fin.)
 */

int esPalindromo(const char *ini, const char *fin) {

    // Caso base
    if (ini >= fin) {
        return 1;
    }

    // Ignorar caracteres que no sean letras al inicio
    if (!isalpha((unsigned char)*ini)) {
        return esPalindromo(ini + 1, fin);
    }

    // Ignorar caracteres que no sean letras al final
    if (!isalpha((unsigned char)*fin)) {
        return esPalindromo(ini, fin - 1);
    }

    // Comparar convirtiendo ambos a minusculas
    if (tolower((unsigned char)*ini) != tolower((unsigned char)*fin)) {
        return 0;
    }

    // Llamada recursiva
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
 * Caso base:      (Cuando los indices estan fuera del mapa o la celda
 * no contiene tierra (#), termina la recursion.)
 * Caso recursivo: (Convertir la celda actual en agua (.) y llamar 
 * recursivamente a las cuatro direcciones.)
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    //Caso base: comprobar los limites del mapa 
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS){
        return;
    }

    //Caso base: si no es tierra, terminar 
    if(mapa[f][c] != '#'){
        return;
    }

    //Convertir tierra en agua 
    mapa[f][c] = '.';

    //Caso recursivo: visitar las cuatro direcciones 
    hundirIsla(mapa, f - 1, c); //Arriba 
    hundirIsla(mapa, f + 1, c); //Abajo
    hundirIsla(mapa, f, c - 1); //Izquierda
    hundirIsla(mapa, f, c + 1); //Derecha
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char mapa[FILAS][COLS + 1]) {
    int islas = 0;
    int f, c;

    //Recorrer las filas 
    for(f = 0; f < FILAS; f++){
        //Recorrer las columnas 
        for(c = 0; c < COLS; c++){
            //Si encontramos tierra 
            if (mapa[f][c] == '#') {
                //Contar una isla 
                islas++;

                //Hundir toda la isla 
                hundirIsla(mapa, f, c);
            }
        }
    }
    return islas;
}

int main(void) {
    int opcion;

    do {
        printf("\n---------- Menu ----------\n");
        printf("1. Ejercicio 1: Palindromo con punteros\n");
        printf("2. Ejercicio 2: Contar islas\n");
        printf("3. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {

            case 1:
                printf("\n---------- Ejercicio 1 ----------\n");
                probar("Anita lava la tina", 1);
                probar("Yo hago yoga hoy", 1);
                probar("Hola mundo", 0);
                break;

            case 2: {
                printf("\n---------- Ejercicio 2 ----------\n");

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
                printf("\nSaliendo del programa...\n");
                break;

            default:
                printf("\nOpcion no valida. Intente nuevamente.\n");
        }

    } while (opcion != 3);

    return 0;
}

