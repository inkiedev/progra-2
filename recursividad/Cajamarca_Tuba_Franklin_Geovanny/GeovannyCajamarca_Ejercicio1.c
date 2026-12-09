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

    if (ini >= fin) {
        return 1;
    }

    // Ignorar espacios por la izquierda
    if (*ini == ' ') {
        return esPalindromo(ini + 1, fin);
    }

    // Ignorar espacios por la derecha
    if (*fin == ' ') {
        return esPalindromo(ini, fin - 1);
    }

    if (tolower(*ini) != tolower(*fin)) {
        return 0;
    }

    // Caso recursivo: avanzar hacia el centro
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
    probar("Somos o no somos", 1);
    probar("A mama Roma le aviva el amor a papa y a papa Roma le aviva el amor a mama", 1);
    return 0;
}
