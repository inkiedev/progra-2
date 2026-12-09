#include <stdio.h>
#include <string.h>
#include <ctype.h>

//EJERCICIO 1. NOMBRE: CALLE VEGA DUSTIN ANDREY
//FECHA: 08/12/2026

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      (Cuando la direccion contenida en ini y fin es distinta y siendo los caracteres distintos, o en si se cruzaron)
 * Caso recursivo: (Cuando ini y fin son la misma en caracter, ini avanza y fin retrocede)
 */
int esPalindromo(const char *ini, const char *fin){ 
	
    if (ini >= fin){
    	if (*ini == *fin){
    		return 1;
		}else{
			return 0;
		}
	}
	
	if(*ini == ' ') return esPalindromo(ini+1,fin);
	if(*fin == ' ') return esPalindromo(ini,fin-1);
	
	if (*ini == *fin || abs(*fin-*ini) == 32){
		return esPalindromo(ini+1,fin-1);
	}else{
		return 0;
	}

}

/* ---------- No modifiques lo de abajo ---------- */
void probar(const char *texto, int esperado) {
	int obtenido;
	if (strlen(texto) == 1){ // Caso si la palabra es solo 1 caracter
		obtenido = 1;
	}else{
		obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
	}
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}


int main(void) {
	printf("EJERCICIO 1: PALABRAS PALINDROMAS\n\n");
    probar("Anita lava la tina", 1);
    probar("Yo hago yoga hoy", 1);
    probar("Hola mundo", 0);
    probar("c", 1);
    return 0;
}
