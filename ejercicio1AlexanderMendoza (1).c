#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base: si ini es mayor o igual a fin entonces los anteriores caracteres son iguales por lo que es palindromo
 * Caso recursivo: al mover ini y fin, los punteros estan en posiciones validas con caracteres, en este punto usamos tolower y verificamos:
 	1- si son diferentes, no son polindromos, retornamos 0
 	2-si son iguales, hacemos el caso recusivo, llamnando la funcion con los parametros ini -> ini+1 y fin->fin-1
 */
int esPalindromo(const char *ini, const char *fin) {
    if(ini>=fin){
    	return  1;
	}
	
	if(!isalpha(*ini)) return esPalindromo(ini+1, fin);//ini no es letra, avanzamos una posicion a ini
    if(!isalpha(*fin)) return esPalindromo(ini, fin-1);//fin no es letra, retrocedemos una posicion a fin
    
    //En este punto estan en caracteres validos, ignoramos minusculas y mayusculas con tolower y evaluamos
    if(tolower(*fin)!=tolower(*ini)) return 0;//no son iguales caracteres, retorno 0
    else return esPalindromo(ini+1, fin-1);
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
