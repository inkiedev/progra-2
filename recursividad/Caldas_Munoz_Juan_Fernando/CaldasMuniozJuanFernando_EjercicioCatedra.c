//Nombre: Juan Fernando Caldas Muñoz

#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Declaracion de funciones
void primerEjercicio();
int esPalindromo(const char *ini, const char *fin);
void probar(const char *texto, int esperado);

#define FILAS 5
#define COLS  8   /* cada fila tiene 8 caracteres (+1 para el '\0') */
void segundoEjercicio();
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c);
int contarIslas(char mapa[FILAS][COLS + 1]);

int main(){
	int opcionMenu;
	
	do{
		printf("\n\n================================ MENU GENERAL ================================\n");
		printf("1. Ejercicio 1: Palindromo con punteros\n");
		printf("2. Ejercicio 2: Contar islas\n");
		printf("3. Salir\n");
		printf("Eliga una opcion: ");
		scanf("%d", &opcionMenu);
		
		switch(opcionMenu){
			
			case 1: //Ejercicio 1: Palíndromo con punteros
				primerEjercicio();
				break;
			
			case 2: //Ejercicio 2: Contar islas
				segundoEjercicio();
				break;
				
			case 3: //Salir
				
				break;
				
			default:
				printf("Esa opcion no existe, eliga otra porfavor\n");
				break;
		}
		
	}while(opcionMenu != 3);
	
	return 0;
}

//Funciones extras

//---------------------------------- Primer Ejercicio ----------------------------------
/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      Cuando ini y fin llegan a la misma posicion significa que todos los caracteres si coinciden
 * Caso recursivo: Se ignoraran los caracteres que no sean letras, Se ignoraran las mayusculas y se avanzara hacia el centro
 */
 
void primerEjercicio(){
	probar("Anita lava la tina", 1);
	probar("Yo hago yoga hoy", 1);
	probar("Hola mundo", 0);
	
    return;
}

int esPalindromo(const char *ini, const char *fin){
	if(ini >= fin){ //Caso base
		return 1;
	}
	
	if(isalpha((unsigned char)*ini) == 0){ //Ignora los caracteres que no sean letras al inicio
		return esPalindromo(ini + 1, fin);
	}
	
	if(isalpha((unsigned char)*fin) == 0){ //Ignora los caracteres que no sean letras al final
		return esPalindromo(ini, fin - 1);
	}
	
	if(tolower((unsigned char)*ini) != tolower((unsigned char)*fin)){ // Comparar las letras sin importar las mayusculas
		return 0;
	}
	
	return esPalindromo(ini + 1, fin - 1); //Se avanza hacia el centro
}

/* ---------- No modifiques lo de abajo ---------- */
void probar(const char *texto, int esperado){
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado, obtenido == esperado ? "OK" : "FALLO");
}


//---------------------------------- Segundo Ejercicio ----------------------------------
/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base:      Cuando la posicion esta fuera de los limites del mapa o la celda no contiene tierra terminara la funcion
 * Caso recursivo: Si encuentra tierra la cambia por agua y llama nuevamente a hundirIsla() en las cuatro direcciones
 */
void segundoEjercicio(){
	char mapa[FILAS][COLS + 1] = {
		"##..#...",
		"#...#..#",
		"..#....#",
		"..#..#..",
		".....###"
	};
	
	int islas = contarIslas(mapa);
	
	printf("Islas encontradas: %d (esperado 5)  %s\n", islas, islas == 5 ? "OK" : "FALLO");
	
	return;
}

void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c){
	
	if ((f < 0) || (f >= FILAS) || (c < 0) || (c >= COLS)){ //Se comprueba los limites del mapa
		return;
	}
	
	if (mapa[f][c] == '.') { //Si no es tierra termina
		return;
	}
	
	mapa[f][c] = '.'; //Marcar la tierra como agua
	
	// Se llaman recursivamente en las cuatro direcciones
	hundirIsla(mapa, f - 1, c);
	hundirIsla(mapa, f + 1, c);
	hundirIsla(mapa, f, c - 1);
	hundirIsla(mapa, f, c + 1);
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles).*/
int contarIslas(char mapa[FILAS][COLS + 1]){
	int contador = 0;
	
	for (int f = 0; f < FILAS; f++){
		
		for (int c = 0; c < COLS; c++){
			
			if (mapa[f][c] == '#') {
				contador++;
				hundirIsla(mapa, f, c);
			}
		
		}
		
	}
	
	return contador;
}