#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define FILAS 5
#define COLS  8   /* cada fila tiene 8 caracteres (+1 para el '\0') */

/*
 * Ejercicio 1: Palindromo con punteros
 		//Nombre: José Gutama
 		//Fecha: 08 / 12 / 2026
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      El caso base es cuando los dos punteros que recorren cada letra se encuentran en la misma dirección
 * Caso recursivo: Se verifica que no se vayan a comparar un espacio con una letra y luego se avanza la dirreccion de los punteros, ahi se realiza recursividad, dando esta nueva direccion
 					al llegar al caso base es que se vuelve y se empiezan las comparaciones
 */


int esPalindromo(const char *ini, const char *fin);
void probar(const char *texto, int esperado);
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c);
int contarIslas(char mapa[FILAS][COLS + 1]);

int main(void) {
	
	int menu;
	
	printf("Menu_____________________\n"
	"1) Ejercicio Palindromos\n"
	"2) Elercicios Islas\n"
	"opcion: ");
	scanf("%d", &menu);
	
	do{
		switch(menu){
			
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
			    int islas = contarIslas(mapa);
			    printf("Islas encontradas: %d (esperado 5)  %s\n", islas,
			           islas == 5 ? "OK" : "FALLO");
				break;
			}
			
			default:{
				break;
			}
		}
	}
    
    return 0;
}

//FUNCIONES EJERCICIO 1==============================================================================

int esPalindromo(const char *ini, const char *fin) {
    /* TODO: escribe tu solucion aqui */
    int esperado=1;
    
    if(ini==fin){
    	esperado=1;
    	return esperado;
	}
	
	ini++;
	fin--;
	
	if(*ini==' '){
		ini++;
	}else if(*fin==' '){
		fin--;
	}
	esPalindromo(ini, fin);
	
	if(tolower(*ini)!=tolower(*fin)){
		printf("fallo en: |%c| |%c|\n", *ini, *fin);
		esperado=0;
	}
	
    return esperado;
}

void probar(const char *texto, int esperado) {
	
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
           
}

//FUNCIONES EJERCICIO 2==============================================================================

/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base:      (escribe aqui cual es)
 * Caso recursivo: (escribe aqui cual es)
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    
}

int contarIslas(char mapa[FILAS][COLS + 1]) {
    
    return 0;
}

