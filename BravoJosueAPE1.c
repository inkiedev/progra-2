#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define FILAS 5
#define COLS 8

/*
- Ejercicio 1: Palindromo con punteros
- Caso base:      ini >= fin
- Caso recursivo: esPalindromo(ini + 1, fin - 1)

- Ejercicio 2: Contar islas
- Caso base:      f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#'
- Caso recursivo: hundirIsla en las 4 direcciones (f-1, f+1, c-1, c+1)
 */

int menu(){
	int opci;
	int c;
	printf("========MENU=========\n");
	printf("---------------------\n");
	printf("1 --> Palindromos\n");
	printf("2 --> Contar islas\n");
	printf("3 --> Salir\n");
	scanf("%d",&opci);
	while((c=getchar())!='\n' && c!=EOF);
	return opci;
}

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

void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#') {
        return;
    }

    mapa[f][c] = '.';

    hundirIsla(mapa, f - 1, c);
    hundirIsla(mapa, f + 1, c);
    hundirIsla(mapa, f, c - 1);
    hundirIsla(mapa, f, c + 1);
}

int contarIslas(char mapa[FILAS][COLS + 1]) {
    int total = 0;

    for (int f = 0; f < FILAS; f++) {
        for (int c = 0; c < COLS; c++) {
            if (mapa[f][c] == '#') {
                total++;
                hundirIsla(mapa, f, c);
            }
        }
    }

    return total;
}

int tamanoIsla(char mapa[FILAS][COLS + 1], int f, int c) {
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

int main(void) {
	int opcion;
	int ejecutar=1;
	
	while(ejecutar){
		opcion=menu();
		system("cls");
		switch(opcion){
			case 1:{
				probar("Anita lava la tina", 1);
    			probar("Yo hago yoga hoy", 1);
    			probar("Hola mundo", 0);
				break;
			}
			
			case 2:{
				char mapa[FILAS][COLS + 1] = {
			        "##..#...",
			        "#...#..#",
			        "..#....#",
			        "..#..#..",
			        ".....###"
			    };
			    char copia[FILAS][COLS + 1];
			    for (int i = 0; i < FILAS; i++) {
			        for (int j = 0; j <= COLS; j++) {
			            copia[i][j] = mapa[i][j];
			        }
			    }
			    
			    int islas = contarIslas(mapa);
			    printf("Islas encontradas: %d (esperado 5)  %s\n", islas,
			           islas == 5 ? "OK" : "FALLO");
			           
			    int maxTamano = 0;
			    for (int f = 0; f < FILAS; f++) {
			        for (int c = 0; c < COLS; c++) {
			            if (copia[f][c] == '#') {
			                int tam = tamanoIsla(copia, f, c);
			                if (tam > maxTamano) {
			                    maxTamano = tam;
			                }
			            }
			        }
			    }
			    printf("Isla mas grande: %d (esperado 4)  %s\n", maxTamano,
			           maxTamano == 4 ? "OK" : "FALLO");
				break;
			}
			
			case 3:{
				ejecutar=0;
				printf("Saliendo del programa con exito.\n");
				break;
			}
			default:{
				printf("Ingrese una opcion correcta.\n");
				break;
			}
   		}
	}
    
    return 0;
}