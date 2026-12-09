#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      
 	cuando el puntero ini sea mayor o igual que fin
 * Caso recursivo: 
 	comparar los punteros sumando al de izqueirdo y restando el derecho
 */
int esPalindromo(const char *ini, const char *fin) {
    
	if( ini >= fin) return 1;
	
	if( *ini == ' '){
		return esPalindromo(ini++, fin);
	}else if( *fin == ' ' ){
		return esPalindromo(ini, fin--);
	}
	if(tolower(*ini) == tolower(*fin)){
		return 1;
	}else return 0;
	
	return esPalindromo(ini++, fin--);
    

}

/* ---------- No modifiques lo de abajo ---------- */
void probar(const char *texto, int esperado) {
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

int main(void) {
    probar("Anita lava la tina", 1);
    probar("Yo hago yoga hoy", 1);
    probar("Hola mundo", 0);
    return 0;
}

