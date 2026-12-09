//Nombre: Maria Carolina Cobos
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
 * Caso base:      los punteros se cruzan o coinciden
 * Caso recursivo: Comparar caracteres y avanzar hacia el centro
 */
int esPalindromo(const char *ini, const char *fin) {
    
    //Ignorar espacios al inicio
    if(ini>fin){
    	return 1;
	}
	
	if(*ini == ' '){
		return esPalindromo(ini+1, fin);
	}
	
	//Ignorar los espacios al final
	if(*fin == ' '){
		return esPalindromo(ini, fin-1);
	}
	
	//Caso base
	if(ini>=fin){
		return 1;
	}
	
	//Comparar caracteres ignorando mayusculas
	if (tolower((unsigned char)*ini) != tolower((unsigned char)*fin)) {
        return 0;
    }
    
    //Caso recursivo
    return esPalindromo(ini+1, fin-1);
}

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
 * Caso base:      Se sale del mapa o no hay tierra
 * Caso recursivo: Hundir la tierra y revisar las cuatro dimensiones
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
	
    //Caso base: fuera del mapa
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS) {
        return;
    }
    
    // Caso base: no es tierra
    if (mapa[f][c] != '#') {
        return;
    }
    
    // Convertir tierra en agua
    mapa[f][c] = '.';

    // Caso recursivo
    hundirIsla(mapa, f - 1, c); // Arriba
    hundirIsla(mapa, f + 1, c); // Abajo
    hundirIsla(mapa, f, c - 1); // Izquierda
    hundirIsla(mapa, f, c + 1); // Derecha
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char mapa[FILAS][COLS + 1]) {
	
    int islas = 0;
    int f, c;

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

//Funcion para ejecutar ejercicio 1

void ejecutarPalindromo() {

    printf("EJERCICIO 1: PALINDROMO\n");
    probar("Anita lava la tina", 1);
    probar("Yo hago yoga hoy", 1);
    probar("Hola mundo", 0);
}

//Funcion para ejecutar ejercicio 2
void ejecutarIslas(){
	char mapa[FILAS][COLS + 1] = {
        "##..#...",
        "#...#..#",
        "..#....#",
        "..#..#..",
        ".....###"
    };
    
    int islas;
    int f, c;
    
    printf("EJERCICIO 2: ISLAS\n");
    printf("\nMAPA ORIGINAL:\n\n");

    // Mostrar el mapa
    for (f = 0; f < FILAS; f++) {

        for (c = 0; c < COLS; c++) {
            printf("%c ", mapa[f][c]);
        }

        printf("\n");
    }
    
    islas=contarIslas(mapa);
    printf("Islas encontradas: %d (esperado 5)  %s\n", islas,
           islas == 5 ? "OK" : "FALLO");
}


int main(void) {
    int opcion, ch;
    do{
    	printf("\n------MENU------\n");
    	printf("1. Ejercicio 1 - Palindromo\n");
        printf("2. Ejercicio 2 - Contar islas\n");
        printf("3. Salir\n");

        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
		
		switch (opcion) {

            case 1:
                ejecutarPalindromo();
                break;

            case 2:
                ejecutarIslas();
                break;

            case 3:
                printf("\nSaliendo del programa...\n");
                break;

            default:
                printf("\nOpcion incorrecta.\n");
        }

    } while (opcion != 3);

}