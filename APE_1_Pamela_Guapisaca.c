#include <stdio.h>
#include <string.h>
#include <ctype.h>
//Para el ejercicio 2
#define FILAS 5
#define COLS  8  /* cada fila tiene 8 caracteres (+1 para el '\0') */
//--------------------------------------------------------------
int MENU(){
	int opcion;
	printf("--->APE-01 COMPUTACION<---\n");
	printf("[1] Ejercicio 1\n");
	printf("[2] Ejercicio 2\n");
	printf("[3] Salir\n");
	scanf("%d", &opcion);
	while(getchar()!='\n');
	return opcion;
}
//--------------------------------------------------------------

/*
 * Ejercicio 1: Palindromo con punteros
 * Devuelve 1 si el texto entre ini y fin es palindromo, 0 si no.
 * Ignora espacios y mayusculas. NO uses bucles (for/while).
 *
 * Caso base:     	if(inicio >=fin);
 * Caso recursivo: esPalindromo(ini+1, fin-1) aqui estamos acortando la palabra por derecha e izquierda
 */
int esPalindromo(const char *ini, const char *fin) {
   	if(ini>=fin);
    return 1;
    if(*ini==' '){
    	return esPalindromo(ini + 1, fin);
	}
	if(*fin==' '){
		return esPalindromo(ini, fin-1);
	}
	if(tolower(*ini)!=tolower(*fin)) return 0;
	return esPalindromo(ini+1, fin-1);
}

/* ---------- No modifiques lo de abajo ---------- */
void probar(const char *texto, int esperado) {
    int obtenido = esPalindromo(texto, texto + strlen(texto) - 1);
    printf("%-20s -> %d (esperado %d)  %s\n", texto, obtenido, esperado,
           obtenido == esperado ? "OK" : "FALLO");
}
//--------------------------------------------------------------
/*
 * Ejercicio 2: Contar islas
 * '#' = tierra, '.' = agua. Una isla es un grupo de '#' conectados
 * arriba, abajo, izquierda o derecha.
 *
 * hundirIsla (RECURSIVA): convierte en '.' toda la isla que contiene (f, c).
 * Caso base:      if(f<0 || f >=FILAS || c<0 || c>=COLS){
    	return;
	}
 * Caso recursivo: el hundir islas por todos los extremos 
 */
void hundirIsla(char mapa[FILAS][COLS + 1], int f, int c) {
    if(f <0 || f >=FILAS || c<0 || c>=COLS || mapa[f][c]!='#'){
    	return;
	}
	
	mapa[f][c]='.';
	hundirIsla(mapa, f-1, c);
	hundirIsla(mapa, f+1, c);
	hundirIsla(mapa, f, c-1);
	hundirIsla(mapa, f, c+1);
}

/* contarIslas: recorre el mapa (aqui SI puedes usar bucles). */
int contarIslas(char mapa[FILAS][COLS + 1]) {
	int contador=0, i, j;
	for(i=0; i<FILAS; i++){
		for(j=0; j<COLS; j++){
			if(mapa[i][j]=='#'){
				contador++;
				hundirIsla(mapa, i, j);
			}
			 
		}
	}
    return contador;
}




int main(void) {
	int opcion;
	do{
		opcion=MENU();
		switch(opcion){
			case 1:{
				probar("Anita lava la tina", 1);
    			probar("Yo hago yoga hoy", 1);
   				probar("Hola mundo", 0);
				break;
			}
			case 2:{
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
				break;
			}
			case 3:{
				printf("Cerrando APE...\n");
				break;
			}
			default:
				printf("No hay esa opcion\n");
				break;
		}
		
	}while(opcion!=3);
    
    return 0;
}