#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

#define FILAS 5
#define COLS  8


//funcion que hace el proceso de la pregunta 1
void pregunta1(void);
//funcion que hace el proceso de la pregunta 2
void pregunta2(void);
//funcion de probar el palindormo
void probar(const char *texto, int esperado);
//funcion que se usa para verficacion
int esPalindromo(const char *ini, const char *fin);
//fun cion para hudir islas
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c);
//funcion para contar islas 
int contarIslas(char mapa[FILAS][COLS + 1]);
int main(void){
    int opc;
    do{
        printf("\n--------------------------------------------------\n");
        printf("\n       UNIVERSIDAD DE CUENCA: PROGRAMACION 2\n");
        printf("                        APE #2");
        printf("\n--------------------------------------------------\n");
        printf("1. Pregunta 1\n");
        printf("2. Pregunta 2\n");
        printf("3. Salir");
        printf("\n--------------------------------------------------\n");
        printf("Elija una opcion: ");
        scanf("%d", &opc);
        getchar();
        switch (opc){
            case 1:
                pregunta1();
                break;
            case 2:
                pregunta2();
                break;
            case 3:
                printf("Saliendo......\n");
                break;
            default:
                printf("ERROR: Opcion invalida\n");
                break;
        }
    } while (opc!=3);
    
    return 0;
}
int esPalindromo(const char *ini, const char *fin) {
    if (ini >= fin)
        return 1;
    if (!isalpha((unsigned char)*ini))
        return esPalindromo(ini + 1, fin);
    if (!isalpha((unsigned char)*fin))
        return esPalindromo(ini, fin - 1);
    if (tolower((unsigned char)*ini) != tolower((unsigned char)*fin))
        return 0;
    return esPalindromo(ini + 1, fin - 1);
}
void probar(const char *texto, int esperado) {
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}
void pregunta1(void){
    /*
    * Caso base:      si ini >= fin, los punteros se cruzaron -> return 1
    * Caso recursivo: si *ini no es letra, avanzar ini; si *fin no es letra,
    *                 retroceder fin; si ambas son letras y difieren
    *                 (tolower) -> 0; si son iguales -> esPalindromo(ini+1, fin-1)
    */
    probar("Anita lava la tina", 1);
    probar("Yo hago yoga hoy", 1);
    probar("Hola mundo", 0);
}

/*
 * Caso base:      (f,c) fuera del mapa o mapa[f][c] != '#' -> return
 * Caso recursivo: es '#': ponerlo en '.' y llamar a las 4 vecinas
 *                 (abajo, arriba, derecha, izquierda)
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c){
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#')
        return;
    mapa[f][c] = '.';          
    hundirIsla(mapa, f + 1, c);
    hundirIsla(mapa, f - 1, c);
    hundirIsla(mapa, f, c + 1);
    hundirIsla(mapa, f, c - 1);
}

int contarIslas(char mapa[FILAS][COLS + 1]) {
    int n = 0;
    for (int f = 0; f < FILAS; f++)
        for (int c = 0; c < COLS; c++)
            if (mapa[f][c] == '#') {
                n++;
                hundirIsla(mapa, f, c);
            }
    return n;
}

void pregunta2(void){
    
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
}