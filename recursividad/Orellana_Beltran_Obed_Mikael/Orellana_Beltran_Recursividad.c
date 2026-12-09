// Nombre: Orellana Beltran Obed Mikael
// Fecha: 08/12/2026

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define FILAS 5
#define COLS  8   // cada fila tiene 8 caracteres (+1 para el '\0')

// Prototipos de Funciones
int verificar(int n);
int esPalindromo(const char *ini, const char *fin);
void probar(const char *texto, int esperado);
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c);
int contarIslas(char mapa[FILAS][COLS + 1]);

// MAIN
int main(){
    int opcion = 0;
    int lectura = 0;

    // MENU
    do{
        printf("\n_-_-_-MENU_-_-_-\n");
        printf("\n1. Palindromo con punteros");
        printf("\n2. Contar islas");
        printf("\n3. Salir del programa");

        printf("\n>Seleccione una opcion: ");
        lectura = scanf("%d", &opcion);

        // Si se acabo la entrada, salir
        if(lectura == EOF){
            opcion = 3;
            continue;
        }
        if(verificar(lectura) == 0){
            opcion = 0;
            continue;
        }

        switch(opcion){
            case 1:
                printf("\n");
                probar("Anita lava la tina", 1);
                probar("Yo hago yoga hoy", 1);
                probar("Hola mundo", 0);
                break;

            case 2: {
                // El mapa se crea cada vez porque contarIslas lo hunde
                char mapa[FILAS][COLS + 1] = {
                    "##..#...",
                    "#...#..#",
                    "..#....#",
                    "..#..#..",
                    ".....###"
                };
                int islas = contarIslas(mapa);

                printf("\nIslas encontradas: %d (esperado 5)  ", islas);
                if(islas == 5){
                    printf("OK\n");
                }else{
                    printf("FALLO\n");
                }
                break;
            }

            case 3:
                printf("\nSaliendo.....\n");
                break;

            default:
                printf("\nOpcion No valida, vuelva a ingresar\n");
                break;
        }
    }while(opcion != 3);

    return 0;
}

// FUNCIONES

// Limpiar Buffer (devuelve 1 = bien y 0 si no)
int verificar(int n){
    int c;

    // Vaciar lo que quedo en la linea
    while((c = getchar()) != '\n' && c != EOF);

    if(n != 1){
        printf("\nEntrada invalida\n");
        return 0;
    }
    return 1;
}

// EJERCICIO 1: PALINDROMO

/*
 Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no
 Ignora espacios y mayusculas, sin bucles
 Caso base:      ini >= fin (los punteros se cruzan o se juntan, ya se reviso todo)
 Caso recursivo: comparar las letras de los extremos y llamar con ini + 1 y fin - 1
 */
int esPalindromo(const char *ini, const char *fin){
    // Caso Base: los punteros se cruzaron o apuntan al mismo caracter
    if(ini >= fin){
        return 1;
    }

    // Saltar el caracter de la izquierda si no es letra
    if(!isalpha(*ini)){
        return esPalindromo(ini + 1, fin);
    }

    // Saltar el caracter de la derecha si no es letra
    if(!isalpha(*fin)){
        return esPalindromo(ini, fin - 1);
    }

    // Si las letras de los extremos son distintas, no es palindromo
    if(tolower(*ini) != tolower(*fin)){
        return 0;
    }

    // Caso Recursivo: revisar lo que queda entre los extremos
    return esPalindromo(ini + 1, fin - 1);
}

// Comparar el resultado con el esperado
void probar(const char *texto, int esperado){
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

// EJERCICIO 2: ISLAS

/*
 Convierte en '.' toda la isla que contiene (f, c)
 Caso base:      la celda esta fuera del mapa o no es '#'
 Caso recursivo: convertir la celda en '.' y llamar en las 4 direcciones
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c){
    // Caso Base: celda fuera del mapa
    if(f < 0 || f >= FILAS || c < 0 || c >= COLS){
        return;
    }

    // Caso Base: celda que no es tierra
    if(mapa[f][c] != '#'){
        return;
    }

    // Convertir la celda en agua
    mapa[f][c] = '.';

    // Caso Recursivo: arriba, abajo, izquierda y derecha
    hundirIsla(mapa, f - 1, c);
    hundirIsla(mapa, f + 1, c);
    hundirIsla(mapa, f, c - 1);
    hundirIsla(mapa, f, c + 1);
}

// Recorrer el mapa y contar las islas
int contarIslas(char mapa[FILAS][COLS + 1]){
    int i;      // declaradas antes del for por si Dev-C++ compila en modo antiguo
    int j;
    int islas = 0;

    for(i = 0; i < FILAS; i++){
        for(j = 0; j < COLS; j++){
            // Al encontrar tierra, sumar una isla y hundirla entera
            if(mapa[i][j] == '#'){
                islas++;
                hundirIsla(mapa, i, j);
            }
        }
    }

    return islas;
}