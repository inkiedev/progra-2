
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base: if (ini >= fin)
 * Caso recursivo: return esPalindromo(ini + 1, fin - 1);
 */
int esPalindromo(const char *ini, const char *fin) {

    // Caso base
    if (ini >= fin) {
        return 1;
    }

    // Ignorar espacios al inicio
    if (*ini == ' ') {
        return esPalindromo(ini + 1, fin);
    }

    // Ignorar espacios al final
    if (*fin == ' ') {
        return esPalindromo(ini, fin - 1);
    }

    // Comparar caracteres ignorando mayusculas
    if (tolower((unsigned char)*ini) != tolower((unsigned char)*fin)) {
        return 0;
    }

    // Caso recursivo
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
