#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Nombre: David Leonel Hurtado Calle
// Fecha: 08//12/2026

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      Cuando los punteros se cruzan o son iguales (ini >= fin), ya se revisó toda la cadena y devuelve 1. También si dos caracteres válidos no coinciden, devuelve 0.
 * Caso recursivo: Si algún extremo no es letra (!isalpha), se avanza o retrocede ese puntero. Si ambos son letras iguales (en minúscula), se llama recursivamente avanzando ini (ini + 1) y retrocediendo fin (fin - 1).
 */
int esPalindromo(const char *ini, const char *fin) {
    // Caso base 1: Los punteros se encontraron o se cruzaron
    if (ini >= fin) {
        return 1;
    }

    // Caso recursivo 1: Ignorar caracteres que no son letras en el inicio
    if (!isalpha((unsigned char)*ini)) {
        return esPalindromo(ini + 1, fin);
    }

    // Caso recursivo 2: Ignorar caracteres que no son letras en el final
    if (!isalpha((unsigned char)*fin)) {
        return esPalindromo(ini, fin - 1);
    }

    // Caso base 2: Ambos son letras, pero no coinciden (ignorando mayúsculas/minúsculas)
    if (tolower((unsigned char)*ini) != tolower((unsigned char)*fin)) {
        return 0;
    }

    // Caso recursivo 3: Las letras coinciden, evaluar el interior de la cadena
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