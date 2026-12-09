//Nombre: Alan Cuji Galarza
//Fecha: Martes 8 de diciembre de 2026
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      (escribe aqui cual es)
 * Caso recursivo: (escribe aqui cual es)
 */
int esPalindromo(const char *ini, const char *fin) {
    if(ini==fin){
		return 0;
	}
	if(*ini==*fin){
		esPalindromo(ini++, fin--);
	}
    return 1;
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
