#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      cuando ini es mayor o igual a fin, significa que estamos en el centro, 
 					entonces es palindromo y se devuelve 1.
 * Caso recursivo: se usa isalpha para ignorar los espacios y se avanza al puntero 
 					correspondiente. Si son diferente se devuelve 0 y si son iguales, seguimos
 					avanzando con ini sumandole uno y a fin se le va restando uno.
 */
int esPalindromo(const char *ini, const char *fin) {
    /* TODO: escribe tu solucion aqui */
    if(ini >= fin){
    	return 1;
	}
	
	if(!isalpha((unsigned char)*ini)){
		return esPalindromo(ini + 1, fin);
	}
	
	if(!isalpha((unsigned char)*fin)){
		return esPalindromo(ini, fin -1);
	}
	
	if(tolower((unsigned char)*ini) != tolower((unsigned char)*fin)){
		return 0;
	}
	
    return esPalindromo(ini + 1, fin - 1);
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
