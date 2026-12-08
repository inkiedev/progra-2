
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
- Ejercicio 1: Palindr
omo con punteros
- Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
- Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
- Caso base:      1) Cuando ini >= fin (los punteros se cruzan o coinciden),
                     devuelve 1 (es palindromo).
                  2) Cuando ambos apuntan a letras distintas, devuelve 0.
- Caso recursivo: 1) Si *ini no es letra, avanza ini (ini + 1, fin).
                  2) Si *fin no es letra, retrocede fin (ini, fin - 1).
                  3) Si coinciden (en minuscula), avanza ambos (ini + 1, fin - 1).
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

void probar(const char *texto, int esperado) {
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

//EJERCICIO 2: CONTAR ISLAS (CON PLANTILLA EXACTA + BONUS)

#define FILAS 5
#define COLS  8   //cada fila tiene 8 caracteres (+1 para el '\0') 

/*
 * Bonus: tamanoIsla
 * Calcula recursivamente cuantas celdas '#' tiene una isla y la hunde.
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

/*
- Ejercicio 2: Contar islas
- '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
- arriba, abajo, izquierda o derecha.
 *
- hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
- Caso base:      Si (f, c) esta fuera de los limites del mapa (f < 0, f >= FILAS,
                  c < 0, c >= COLS) o si mapa[f][c] != '#', retorna sin hacer nada.
- Caso recursivo: Si mapa[f][c] == '#', la cambia a '.' y llama a hundirIsla en las
                  4 direcciones ortogonales: arriba (f-1, c), abajo (f+1, c),
                  izquierda (f, c-1) y derecha (f, c+1).
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return;
    }
    
    mapa[f][c] = '.';
    
    hundirIsla(mapa, f - 1, c); /* Arriba */
    hundirIsla(mapa, f + 1, c); /* Abajo */
    hundirIsla(mapa, f, c - 1); /* Izquierda */
    hundirIsla(mapa, f, c + 1); /* Derecha */
}

// contarIslas: recorre el mapa (aqui SI puedes usar bucles). //
int contarIslas(char mapa[FILAS][COLS + 1]) {
    int islas = 0;
    int maxTamano = 0;
    
    for (int f = 0; f < FILAS; f++) {
        for (int c = 0; c < COLS; c++) {
            if (mapa[f][c] == '#') {
                islas++;
                /* Usamos tamanoIsla (que tambien hunde la isla) para obtener el bonus.
                   Si no usaras el bonus, aqui iria directamente: hundirIsla(mapa, f, c); */
                int tam = tamanoIsla(mapa, f, c);
                if (tam > maxTamano) {
                    maxTamano = tam;
                }
            }
        }
    }
    
    printf("Isla mas grande (bonus): %d (esperado 4)\n", maxTamano);
    return islas;
}

// ---------- Pruebas de ambos ejercicios ---------- 
int main(void) {
    /* Pruebas Ejercicio 1 */
    probar("Anita lava la tina", 1);
    probar("Yo hago yoga hoy", 1);
    probar("Hola mundo", 0);

    printf("\n");

    /* Pruebas Ejercicio 2 */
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