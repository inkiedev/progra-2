/*Arianna Izquierdo Toledo
8 de Diciembre de 2026*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define FILAS 5
#define COLS 8

/*Ejercicio 1: Palindromo con punteros 
 	Caso base: cuando los punteros se cruzan o llegan
 	al mismo caracter, significa que se reviso todo el texto.

 	Caso recursivo: ignorar los caracteres que no son letras,
 	comparar las letras en minusculas y avanzar hacia el centro.
 */
 
 int esPalindromo(const char *ini, const char *fin){
 	//caso base
 	if(ini>=fin){
 		return 1;
	 }
	
	//ignora caracteres que no son letras
	if(!isalpha((unsigned char)*fin)){
		return esPalindromo(ini,fin-1);
	}
	
	//compara las letras sin distinguir mayusculas
	if(tolower((unsigned char)*ini)!=tolower((unsigned char)*fin)){
		return 0;
	}
	
	//llamada recursiva
	return esPalindromo(ini + 1, fin-1);
 }
 
 void probar(const char *texto,int esperado){
 	int obtenido=esPalindromo(texto,texto + strlen(texto)-1);
 	printf("%-20s -> %d (esperado %d) %s\n",texto,obtenido,esperado,
	 	obtenido==esperado ? "OK": "FALLO");
 }
 
 /*Ejercicio 2: Contar islas
 	Caso base: cuando la posicion esta fuera del mapa
 	o la celda no contiene tierra (#).

 	Caso recursivo: convertir la tierra en agua (.)
 	y revisar las cuatro direcciones.
 */
 
 void hundirIsla(char mapa[FILAS][COLS + 1],int f, int c){
 	//caso base
 	if(f<0||f>=FILAS || c<0 || c>=COLS || mapa[f][c] != '#'){
 		return;
	 }
	 
	//convierte tierra en agua
	mapa[f][c]='.';
	
	//llamadas recursivas en las cuatro direcciones 
	hundirIsla(mapa, f - 1, c); // Arriba
    hundirIsla(mapa, f + 1, c); // Abajo
    hundirIsla(mapa, f, c - 1); // Izquierda
    hundirIsla(mapa, f, c + 1); // Derecha
 }
 
 //contar islas
 int contarIslas(char mapa[FILAS][COLS + 1]){
 	int islas=0;
 	
 	//recorre filas y columnas
 	for(int f=0;f<FILAS;f++){
 		for(int c=0;c<COLS;c++){
 			if(mapa[f][c]='#'){
 				islas++;
 				
 				//hunde la isla encontrada
 				hundirIsla(mapa,f,c);
			 }
		 }
	 }
	 return islas;
 }
 
 void mostrarMapa(char mapa[FILAS][COLS + 1]){
 	for(int f=0;f<FILAS;f++){
 		printf("%s\n",mapa[f]);
	 }
 }
 
 int main(void){
 	int opcion;

    do {

        printf("\n------------ MENU ------------\n");
        printf("1. Ejercicio 1 - Palindromo\n");
        printf("2. Ejercicio 2 - Contar islas\n");
        printf("3. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {

            case 1:

                printf("\n--- EJERCICIO 1: PALINDROMO ---\n");

                // pruebas
                probar("Anita lava la tina", 1);
                probar("Yo hago yoga hoy", 1);
                probar("Hola mundo", 0);

                break;


            case 2: {

                printf("\n--- EJERCICIO 2: CONTAR ISLAS ---\n");

                // mapa original
                char mapa[FILAS][COLS + 1] = {
                    "##..#...",
                    "#...#..#",
                    "..#....#",
                    "..#..#..",
                    ".....###"
                };

                // cuenta las islas
                int islas = contarIslas(mapa);

                // prueba 
                printf("Islas encontradas: %d (esperado 5)  %s\n", islas,
                       islas == 5 ? "OK" : "FALLO");

                break;
            }


            case 3:

                printf("\nPrograma finalizado.\n");

                break;


            default:

                printf("\nOpcion incorrecta. Intente nuevamente.\n");
        }

    } while (opcion != 3);

    return 0;
 }