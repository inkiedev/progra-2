#include <stdio.h>
#include <string.h>
#include <ctype.h>


///////////////////////
//	EJERICIO 1
/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      cuando ambos punteros se cruzan
 * Caso recursivo: el cuando avanza el puntero hasta antes de cruzarce o llegar al centro
 */
int esPalindromo(const char *ini, const char *fin) {
	

	if(ini>=fin){
		
		return 1;//caso base
	}
	
	
	// Ignorar espacios al inicio
    if (isspace((unsigned char)*ini)) {
        return esPalindromo(ini + 1, fin);
    }

    // Ignorar espacios al final
    if (isspace((unsigned char)*fin)) {
        return esPalindromo(ini, fin - 1);
    }

    // Comparar ignorando mayúsculas
    if (tolower((unsigned char)*ini) == tolower((unsigned char)*fin)) {
        return esPalindromo(ini + 1, fin - 1);
    }
    return 0;

}

/* ---------- No modifiques lo de abajo ---------- */
void probar(const char *texto, int esperado) {
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

////////////////////////////////////////
//EJERCICIO 2
#define FILAS 5
#define COLS  8   /* cada fila tiene 8 caracteres (+1 para el '\0') */

/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).

 */
 
 void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {

    // CASO BASE: salir de los límites de la matriz
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS) {
        return;
    }

    // CASO BASE: si encontramos agua, terminamos
    if (mapa[f][c] == '.') {
        return;
    }

    // Hundimos la tierra convirtiéndola en agua
    mapa[f][c] = '.';

    // CASOS RECURSIVOS: visitar las cuatro direcciones
    hundirIsla(mapa, f - 1, c); // Arriba
    hundirIsla(mapa, f + 1, c); // Abajo
    hundirIsla(mapa, f, c - 1); // Izquierda
    hundirIsla(mapa, f, c + 1); // Derecha
}
 

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char mapa[FILAS][COLS + 1]) {

    int contador = 0;

    for (int f = 0; f < FILAS; f++) {

        for (int c = 0; c < COLS; c++) {

            if (mapa[f][c] == '#') {

                contador++;

                hundirIsla(mapa, f, c);
            }
        }
    }

    return contador;
}



int main(void) {
    
    int opcion;

	
    do{
    	
    	printf("---Menu---\n");
    	printf("1. Polindromo con punteros.\n");
    	printf("2. Contar islas.\n");
    	printf("Seleccione una opcion:");
    	scanf("%d",&opcion);
    	switch(opcion){
    		
    		case 1://polindromo
    		
    		probar("Anita lava la tina", 1);
		    probar("Yo hago yoga hoy", 1);
		    probar("Hola mundo", 0);
    
    			
    		break;
    		
    		case 2:{//contar islas
    		/* ---------- No modifiques lo de abajo ---------- */
		     char mapa[FILAS][COLS + 1]={
		        "##..#...",
		        "#...#..#",
		        "..#....#",
		        "..#..#..",
		        ".....###"};
		    int islas = contarIslas(mapa);
		    printf("Islas encontradas: %d (esperado 5)  %s\n", islas,islas == 5 ? "OK" : "FALLO");
	    			
    		break;
			}
    		
    		case 3:
    			printf("Saliendo...\n");
    		break;
    		default:
    			printf("Opcion no valida.\n");
    		break;
    		
		}
	}while(opcion!=3);
    
    
    
    return 0;
}
