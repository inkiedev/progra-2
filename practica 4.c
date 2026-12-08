#include<stdio.h>
#include <string.h>
#include <ctype.h>

//Xavier Peñaloza

int esPalindromo(const char *ini, const char *fin);
void probar(const char *texto, int esperado);

int main(){

    probar("Anita lava la tina", 1);
    probar("Yo hago yoga hoy", 1);
    probar("Hola mundo", 0);

    return 0;
}

int esPalindromo(const char *ini, const char *fin) {

    if(ini == fin)

        return 1;

    if(isalpha(*ini)==0)

        return esPalindromo(ini+1, fin);

    if(isalpha(*fin) == 0)

        return esPalindromo(ini, fin-1);

    if( tolower(*ini) == tolower(*fin) )

        return esPalindromo(ini+1, fin-1);

    else

        return 0;
}

void probar(const char *texto, int esperado) {

    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      el caso base seria que inicio = final osea cuando se encuentran
 * Caso recursivo: que inicio o fin no sea letras. Y si son iguales 2 caracteres entonces se mueve los punteros
 */