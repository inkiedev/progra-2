//Mateo Guillen, Taller APE 1

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define FILAS 5
#define COLS  8   /* cada fila tiene 8 caracteres (+1 para el '\0') */

//funciones
int esPalindromo(const char *ini, const char *fin);
void probar(const char *texto, int esperado);
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c);
int contarIslas(char mapa[FILAS][COLS + 1]);
int ejercicio1(void);
int ejercicio2(void);

int main()
{
	int opcion;
	
	do
	{
		printf("\n===========================\n");
		printf("1. Ejercicio 1\n2. Ejercicio 2\n3. Salir\n> ");
		scanf("%d", &opcion);
		
		switch(opcion)
		{
			case 1:
				ejercicio1();
				break;
			case 2:
				 ejercicio2();
				break;
			case 3: //salir
				break;
			default:
				printf("Ingrese una opcion valida.\n");
				break;
		}
	} while (opcion != 3);
}

int ejercicio1(void)
{
    probar("Anita lava la tina", 1);
    probar("Yo hago yoga hoy", 1);
    probar("Hola mundo", 0);
    return 0;
}

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:      (escribe aqui cual es)
 * Caso recursivo: (escribe aqui cual es)
 */
int esPalindromo(const char *ini, const char *fin) {
   
   if (ini >= fin)
   	 return 1; //es palindromo, caso base
  
	//ignora caracteres no alfabeticos por la izquierda
   	if(!isalpha((unsigned char)*ini))
   		return esPalindromo(ini + 1, fin);
   			
   	//ignora caracteres no alfabeticos por la derecha
   	if(!isalpha((unsigned char)*fin))
   		return esPalindromo(ini, fin - 1);
   			
   	//deberian ser los mismos caracteres, se ignora si son minusculas o mayusculas
   	if(tolower((unsigned char)*ini) != tolower((unsigned char)*fin))
   		return 0;
   			
   	//si ambos caracteres coinciden
   	return esPalindromo(ini + 1, fin -1);
}

/* ---------- No modifiques lo de abajo ---------- */
void probar(const char *texto, int esperado) {
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}

/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base:      (escribe aqui cual es)
 * Caso recursivo: (escribe aqui cual es)
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c)
{
    // Caso base: fuera del mapa o no es tierra
    if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] != '#')
        return;

    // Se hunde la celda actual para no volver a visitarla
    mapa[f][c] = '.';

    // Caso recursivo: se exploran arriba, abajo, izquierda y derecha
    hundirIsla(mapa, f - 1, c); // Arriba
    hundirIsla(mapa, f + 1, c); // Abajo
    hundirIsla(mapa, f, c - 1); // Izquierda
    hundirIsla(mapa, f, c + 1); // Derecha
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char mapa[FILAS][COLS + 1]) {
    int num_islas = 0;
    
    for (int i = 0; i < FILAS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (mapa[i][j] == '#') {
                ++num_islas;
                hundirIsla(mapa, i, j); // Hunde toda la isla para no contarla de nuevo
            }
        }
    }
    return num_islas;
}

/* ---------- No modifiques lo de abajo ---------- */
int ejercicio2(void)
{
    char mapa[FILAS][COLS + 1] = {
        "##..#...",
        "#...#..#",
        "..#....#",
        "..#..#..",
        ".....###"
    };
    int islas = contarIslas(mapa);
    printf("Islas encontradas: %d (esperado 5)  %s\n", islas,
           islas == 5 ? "OK" : "FALLO");
    return 0;
}
