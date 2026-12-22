/* ================================================================
 *  PROGRAMACION II - PRACTICA DE REFUERZO
 *  Red de contactos: punteros, recursividad, arboles y grafos
 *
 *  Trabaje unicamente en la SECCION 1.
 *  La SECCION 2 genera sus datos y verifica sus resultados.
 * ================================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ##################### SECCION 1: DESARROLLO ##################### */

/* ---------- Datos del estudiante ---------- */
#define MI_NOMBRE "Kevin Lalvay"
#define MI_NUMERO 16      /* numero de lista */

/* ---------- Parte A: analisis ----------
 * Ejecute una vez para obtener sus datos, responda y vuelva a ejecutar. */
int         P_A         = 8;   /* valor final de a                        */
int         P_B         = 21;   /* valor final de b                        */
int         P_C         = 29;   /* valor final de c                        */
int         P_NIVELES   = 6;   /* niveles del arbol (la raiz es el 1)     */
const char *P_POSTORDEN = "Ines";   /* tercera persona en el recorrido postorden */
int         P_PASOS     = 4;   /* pasos de la ruta mas corta indicada     */

/* ---------- Estructura de datos (no modificar) ---------- */
#define MAX 10
typedef struct Persona {
    char nombre[20];
    struct Persona *izq, *der;       /* arbol binario de busqueda por nombre */
    struct Persona *contactos[MAX];  /* grafo no dirigido: lista de contactos */
    int nContactos;
    int visitado;                    /* 1 si ya fue visitada, 0 si no */
} Persona;

void visitar(Persona *p);   /* ya implementada: asigna visitado = 1 */

/* ---------- Ejercicio 1: construccion del arbol (corregir) ---------- */
void insertar(Persona **raiz, Persona *nueva) {
    if (*raiz == NULL) {
    	*raiz = nueva;
        return;
    }
    if (strcmp(nueva->nombre, (*raiz)->nombre) < 0)
        insertar(&(*raiz)->izq, nueva);
    else
        insertar(&(*raiz)->der, nueva);
}

Persona *construirArbol(Persona *gente[], int n) {
    Persona *raiz = NULL;
    int i;
    for (i = 0; i < n; i++)
        insertar(&raiz, gente[i]);
    return raiz;
}

/* ---------- Ejercicio 2: difusion de un mensaje (corregir) ----------
 * Debe devolver cuantas personas reciben el mensaje, incluida p. */
int difundir(Persona *p) {
    if (p == NULL || p->visitado) {
        return 0;
    }

    int i, total = 1; // 1 porque incluye a la persona p
    visitar(p);       // Debe marcar p->visitado = 1 (o true)

    for (i = 0; i < p->nContactos; i++) {
        total += difundir(p->contactos[i]);
    }

    return total;
}

/* ---------- Ejercicio 3: ruta mas corta (implementar) ----------
 * Guarda en ruta[] las personas desde actual hasta destino, ambas incluidas.
 * Devuelve el numero de pasos, o -1 si no existe ruta.
 * Al terminar, todos los campos visitado deben quedar en 0. */
int rutaMasCorta(Persona *actual, Persona *destino, Persona *ruta[]) {
    /* Validación básica */
    if (actual == NULL || destino == NULL) {
        return -1;
    }

    /* Caso base: llegamos al destino */
    if (actual == destino) {
        ruta[0] = actual;
        return 0;
    }

    /* Marcar la persona actual como visitada antes de explorar vecinos */
    actual->visitado = 1;

    int minPasos = -1;
    /* Arreglo temporal para guardar la mejor ruta desde un vecino hasta el destino */
    Persona *mejorSubRuta[100]; 

    for (int i = 0; i < actual->nContactos; i++) {
        Persona *vecino = actual->contactos[i];

        if (vecino != NULL && vecino->visitado == 0) {
            Persona *subRutaTemp[100];
            
            /* Llamada recursiva */
            int pasos = rutaMasCorta(vecino, destino, subRutaTemp);

            /* Si se encontró una ruta válida y es más corta que la actual mejor */
            if (pasos != -1 && (minPasos == -1 || pasos < minPasos)) {
                minPasos = pasos;
                /* Copiar la mejor sub-ruta encontrada (tiene pasos + 1 elementos) */
                for (int j = 0; j <= pasos; j++) {
                    mejorSubRuta[j] = subRutaTemp[j];
                }
            }
        }
    }

    /* RETROCESO (Backtracking): desmarcar al salir para que otros caminos puedan usar este nodo */
    actual->visitado = 0;

    /* Si al menos un vecino llegó al destino */
    if (minPasos != -1) {
        ruta[0] = actual; /* Nos ponemos al inicio */
        /* Copiamos la mejor sub-ruta a continuación */
        for (int j = 0; j <= minPasos; j++) {
            ruta[j + 1] = mejorSubRuta[j];
        }
        return minPasos + 1;
    }

    /* No hay ruta desde actual hacia destino */
    return -1;
}

/* ---------- Ejercicio 4: personas criticas (implementar) ----------
 * Guarda en criticas[] las personas criticas, en orden alfabetico.
 * Devuelve cuantas son. */
int personasCriticas(Persona *raiz, Persona *criticas[]) {
    int cantidad = 0;

    if (raiz == NULL) {
        return 0;
    }

    /* 1. Recursion en el subarbol izquierdo (orden alfabetico) */
    cantidad = personasCriticas(raiz->izq, criticas);

    /* 2. Comprobar si 'raiz' es critica (punto de articulacion) */
    if (raiz->nContactos >= 2) {
        Persona *pila[MAX + 1];
        Persona *visitados[MAX + 1];
        int tope = 0, totalNormal = 0, totalSin = 0, i;

        /* Contar alcanzables normalmente desde raiz */
        pila[tope++] = raiz;
        raiz->visitado = 1;
        visitados[totalNormal++] = raiz;

        while (tope > 0) {
            Persona *u = pila[--tope];
            for (i = 0; i < u->nContactos; i++) {
                Persona *v = u->contactos[i];
                if (v != NULL && !v->visitado) {
                    v->visitado = 1;
                    visitados[totalNormal++] = v;
                    pila[tope++] = v;
                }
            }
        }
        for (i = 0; i < totalNormal; i++)
            visitados[i]->visitado = 0;

        /* Contar alcanzables desde su primer contacto sin pasar por raiz */
        raiz->visitado = 1;
        pila[tope++] = raiz->contactos[0];
        raiz->contactos[0]->visitado = 1;
        visitados[totalSin++] = raiz->contactos[0];

        while (tope > 0) {
            Persona *u = pila[--tope];
            for (i = 0; i < u->nContactos; i++) {
                Persona *v = u->contactos[i];
                if (v != NULL && !v->visitado) {
                    v->visitado = 1;
                    visitados[totalSin++] = v;
                    pila[tope++] = v;
                }
            }
        }
        for (i = 0; i < totalSin; i++)
            visitados[i]->visitado = 0;
        raiz->visitado = 0;

        /* Si al quitarla se alcanzan menos personas, es critica */
        if (totalSin < totalNormal - 1) {
            criticas[cantidad++] = raiz;
        }
    }

    /* 3. Recursion en el subarbol derecho */
    cantidad += personasCriticas(raiz->der, criticas + cantidad);

    return cantidad;
}

// Ejercicio 5
// Ejercicio 5
int darDeBaja(Persona **raiz, const char *nombre) {
    Persona *actual;
    Persona *temp;
    int i, j, k;

    if (*raiz == NULL) {
        return 0;
    }

    if (strcmp(nombre, (*raiz)->nombre) < 0) {
        return darDeBaja(&(*raiz)->izq, nombre);
    }

    if (strcmp(nombre, (*raiz)->nombre) > 0) {
        return darDeBaja(&(*raiz)->der, nombre);
    }

    /* La persona existe */
    actual = *raiz;

    /* 1. Eliminar sus conexiones del grafo */
    for (i = 0; i < actual->nContactos; i++) {
        temp = actual->contactos[i];
        for (j = 0; j < temp->nContactos; j++) {
            if (temp->contactos[j] == actual) {
                for (k = j; k < temp->nContactos - 1; k++) {
                    temp->contactos[k] = temp->contactos[k + 1];
                }
                temp->nContactos--;
                temp->contactos[temp->nContactos] = NULL;
                break;
            }
        }
    }

    /* 2. Eliminar del árbol por reenlace de punteros */
    if (actual->izq == NULL && actual->der == NULL) {
        /* Caso 1: sin hijos */
        *raiz = NULL;
    } else if (actual->izq == NULL) {
        /* Caso 2: solo hijo derecho */
        *raiz = actual->der;
    } else if (actual->der == NULL) {
        /* Caso 3: solo hijo izquierdo */
        *raiz = actual->izq;
    } else {
        /* Caso 4: dos hijos -> reemplazar nodo por el sucesor en inorden */
        Persona *padreSucesor = actual;
        Persona *sucesor = actual->der;

        while (sucesor->izq != NULL) {
            padreSucesor = sucesor;
            sucesor = sucesor->izq;
        }

        /* Si el sucesor no es el hijo derecho inmediato de actual */
        if (padreSucesor != actual) {
            padreSucesor->izq = sucesor->der;
            sucesor->der = actual->der;
        }

        sucesor->izq = actual->izq;
        *raiz = sucesor;
    }

    free(actual);
    return 1;
}
/* ############# SECCION 2: VERIFICACION (NO MODIFICAR) ############# */
static const char *z_lista[20] = {
    "Andres", "Belen", "Carla", "Diego", "Elena", "Fabian", "Gabriela",
    "Hugo", "Ines", "Jorge", "Karen", "Luis", "Mateo", "Nadia", "Oscar",
    "Paula", "Renata", "Sofia", "Tomas", "Valeria" };
static const char *z_nom[MAX];
static int z_am[MAX][MAX], z_dist[MAX][MAX], z_hi[MAX], z_hd[MAX], z_post[MAX];
static int z_ini, z_fin, z_criticas, z_a, z_b, z_c, z_k, z_forma, z_niveles;
static unsigned int z_s;

static int z_azar(int n) {
    z_s = (z_s * 1103515245u + 12345u) & 0x7fffffffu;
    return (int)((z_s >> 16) % (unsigned int)n);
}
static void z_mezclar(int *v, int n) {
    int i, j, t;
    for (i = n - 1; i > 0; i--) { j = z_azar(i + 1); t = v[i]; v[i] = v[j]; v[j] = t; }
}
static int z_cuenta(int m) { int c = 0; while (m) { c += m & 1; m >>= 1; } return c; }
static int z_grado(int i) { int j, g = 0; for (j = 0; j < MAX; j++) g += z_am[i][j]; return g; }

/* Conjunto de personas alcanzables desde ini sin pasar por la persona sin. */
static int z_alcance(int ini, int sin) {
    int m = 1 << ini, r, i, j;
    for (r = 0; r < MAX; r++)
        for (i = 0; i < MAX; i++)
            for (j = 0; j < MAX; j++)
                if ((m >> i & 1) && z_am[i][j] && j != sin) m |= 1 << j;
    return m;
}
static int z_intentar(unsigned int semilla) {
    int pool[20], g[MAX], prof[MAX], pila[MAX + 1], i, j, k, n, extra, uno = 0, g2 = 0, g3 = 0;
    z_s = semilla;
    for (i = 0; i < 5; i++) z_azar(2);
    for (i = 0; i < 20; i++) pool[i] = i;
    for (i = 0; i < MAX; i++) g[i] = i;
    z_mezclar(pool, 20);
    z_mezclar(g, MAX);
    memset(z_am, 0, sizeof z_am);
    z_niveles = 1;
    for (i = 0; i < MAX; i++) {
        z_nom[i] = z_lista[pool[i]];
        z_hi[i] = z_hd[i] = -1;
        prof[i] = 1;
        for (j = 0; i > 0; j = k) {
            int *lado = strcmp(z_nom[i], z_nom[j]) < 0 ? &z_hi[j] : &z_hd[j];
            k = *lado;
            if (k == -1) { *lado = i; prof[i] = prof[j] + 1; break; }
        }
        if (prof[i] > z_niveles) z_niveles = prof[i];
    }
    for (i = 1; i < MAX; i++) {
        if (i == 7) continue;
        j = i < 7 ? z_azar(i) : i - 1;
        z_am[g[i]][g[j]] = z_am[g[j]][g[i]] = 1;
    }
    for (extra = 1 + z_azar(2); extra > 0; ) {
        i = g[z_azar(7)]; j = g[z_azar(7)];
        if (i == j || z_am[i][j]) continue;
        z_am[i][j] = z_am[j][i] = 1;
        extra--;
    }
    z_ini = g[z_azar(7)];
    z_fin = g[z_azar(7)];
    z_a = 3 + z_azar(7); z_b = 11 + z_azar(9); z_c = 21 + z_azar(9); z_k = 2 + z_azar(4); z_forma = z_azar(2);

    for (i = 0; i < MAX; i++)
        for (j = 0; j < MAX; j++) z_dist[i][j] = i == j ? 0 : z_am[i][j] ? 1 : 99;
    for (k = 0; k < MAX; k++)
        for (i = 0; i < MAX; i++)
            for (j = 0; j < MAX; j++)
                if (z_dist[i][k] + z_dist[k][j] < z_dist[i][j]) z_dist[i][j] = z_dist[i][k] + z_dist[k][j];
    for (z_criticas = 0, i = 0; i < MAX; i++) {
        for (j = 0; !z_am[i][j]; j++) ;
        if (z_cuenta(z_alcance(j, i)) < z_cuenta(z_alcance(i, -1)) - 1) z_criticas |= 1 << i;
        if (z_grado(i) >= 2) g2 |= 1 << i;
        if (z_grado(i) >= 3) g3 |= 1 << i;
        uno |= (z_hi[i] == -1) != (z_hd[i] == -1);
    }
    pila[0] = 0; n = 1;
    for (k = MAX; n > 0; ) {
        i = pila[--n];
        z_post[--k] = i;
        if (z_hi[i] != -1) pila[n++] = z_hi[i];
        if (z_hd[i] != -1) pila[n++] = z_hd[i];
    }
    if (z_niveles < 4 || z_niveles > 6 || !uno || z_hi[0] == -1 || z_hd[0] == -1) return 0;
    if (z_hd[z_hi[0]] == -1 || z_hi[z_hd[0]] == -1) return 0;
    if (z_dist[z_ini][z_fin] < 3 || z_dist[z_ini][z_fin] > 5) return 0;
    return z_criticas != g2 && z_criticas != g3;
}
static void z_generar(int numero) {
    unsigned int s = (unsigned int)numero * 7919u + 104729u;
    while (!z_intentar(s)) s += 1000003u;
}
static int z_finalB(void) { return z_forma ? z_b + 2 * z_a - z_k : z_b + z_k; }
static int z_finalA(void) { return z_forma ? z_finalB() : z_a; }
static int z_finalC(void) { return z_forma ? 2 * z_a : z_a + z_b + z_k; }

static Persona *z_gente[MAX];
static int z_llamadas, z_limite, z_aciertos, z_ok[6];

static int z_igual(const char *a, const char *b) {
    while (*a && *b && tolower((unsigned char)*a) == tolower((unsigned char)*b)) { a++; b++; }
    return *a == *b;
}
static void z_terminar(void) {
    static const int vale[6] = { 0, 2, 2, 3, 3, 4 };
    int i, p = z_aciertos;
    FILE *f = fopen("bitacora.txt", "a");
    for (i = 1; i <= 5; i++) if (z_ok[i]) p += vale[i];
    printf("\n------------------------------------------------------------\n");
    printf("Analisis: %d de 6\n", z_aciertos);
    for (i = 1; i <= 5; i++) printf("Ejercicio %d: %s\n", i, z_ok[i] ? "correcto" : "pendiente");
    printf("Puntaje: %d.%d de 10\n", p / 2, p % 2 * 5);
    if (f) {
        fprintf(f, " | ejercicios:");
        for (i = 1; i <= 5; i++) fprintf(f, " %d=%s", i, z_ok[i] ? "correcto" : "pendiente");
        fprintf(f, " | %d.%d de 10", p / 2, p % 2 * 5);
        fclose(f);
    }
    exit(0);
}
static void z_anotar(void) {
    int c, n = 1;
    FILE *f = fopen("bitacora.txt", "r");
    if (f) { while ((c = fgetc(f)) != EOF) n += c == '#'; fclose(f); }
    f = fopen("bitacora.txt", "a");
    if (!f) return;
    fprintf(f, "\n#%d %s (lista %d) | a=%d b=%d c=%d niveles=%d postorden=%s pasos=%d | analisis %d de 6",
            n, MI_NOMBRE, MI_NUMERO, P_A, P_B, P_C, P_NIVELES, P_POSTORDEN, P_PASOS, z_aciertos);
    fclose(f);
}
void visitar(Persona *p) {
    p->visitado = 1;
    if (z_limite == 60) printf("%s ", p->nombre);
    if (++z_llamadas > z_limite) {
        printf("...\n  Pendiente: la recursion no termina. Corrija difundir para continuar.\n");
        z_terminar();
    }
}
/* Deja el arbol y el grafo en su estado inicial. */
static Persona *z_preparar(void) {
    int i, j;
    for (i = 0; i < MAX; i++) {
        z_gente[i]->visitado = z_gente[i]->nContactos = 0;
        z_gente[i]->izq = z_hi[i] == -1 ? NULL : z_gente[z_hi[i]];
        z_gente[i]->der = z_hd[i] == -1 ? NULL : z_gente[z_hd[i]];
        for (j = 0; j < MAX; j++)
            if (z_am[i][j]) z_gente[i]->contactos[z_gente[i]->nContactos++] = z_gente[j];
    }
    z_llamadas = 0;
    return z_gente[0];
}
static int z_indice(const Persona *p) { int i; for (i = 0; i < MAX; i++) if (z_gente[i] == p) return i; return -1; }

/* Recorre el arbol y comprueba que contenga exactamente a las personas de vivos. */
static void z_recorrer(Persona *r, int vivos, int *vistos, const char **antes, int *mal) {
    int i;
    if (r == NULL || *mal) return;
    i = z_indice(r);
    if (i == -1 || !(vivos >> i & 1)) { *mal = 2; return; }
    if (*vistos >> i & 1) { *mal = 1; return; }
    *vistos |= 1 << i;
    z_recorrer(r->izq, vivos, vistos, antes, mal);
    if (*mal) return;
    if (strcmp(r->nombre, z_nom[i]) || (*antes && strcmp(*antes, z_nom[i]) >= 0)) { *mal = 1; return; }
    *antes = z_nom[i];
    z_recorrer(r->der, vivos, vistos, antes, mal);
}
static int z_estado(Persona *raiz, int vivos) {
    int i, j, m, mal = 0, vistos = 0;
    const char *antes = NULL;
    z_recorrer(raiz, vivos, &vistos, &antes, &mal);
    if (mal) return mal;
    if (vistos != vivos) return 1;
    for (i = 0; i < MAX; i++) {
        if (!(vivos >> i & 1)) continue;
        if (z_gente[i]->nContactos < 0 || z_gente[i]->nContactos > MAX) return 3;
        for (m = 0, j = 0; j < z_gente[i]->nContactos; j++) {
            int k = z_indice(z_gente[i]->contactos[j]);
            if (k == -1 || (m >> k & 1)) return 3;
            m |= 1 << k;
        }
        for (j = 0; j < MAX; j++)
            if ((m >> j & 1) != (z_am[i][j] && (vivos >> j & 1))) return 3;
    }
    return 0;
}
static int z_nota(const char *que, int bien) {
    printf("  %-12s %s\n", que, bien ? "correcto" : "incorrecto");
    return bien;
}
static void z_enunciado(void) {
    int i, j;
    printf("RED DE CONTACTOS - %s, lista %d\n\n", MI_NOMBRE, MI_NUMERO);
    printf("Orden de insercion en el arbol:\n  ");
    for (i = 0; i < MAX; i++) printf("%s%s", z_nom[i], i < MAX - 1 ? ", " : "\n\n");
    printf("Contactos:\n");
    for (i = 0; i < MAX; i++) {
        printf("  %-9s:", z_nom[i]);
        for (j = 0; j < MAX; j++) if (z_am[i][j]) printf(" %s", z_nom[j]);
        printf("\n");
    }
    printf("\nPARTE A: ANALISIS\n\nCodigo para P_A, P_B y P_C:\n");
    printf("  int a = %d, b = %d, c = %d;\n", z_a, z_b, z_c);
    if (z_forma) {
        printf("  int *p = &a, *q = &c, **r = &q;\n  **r = *p * 2;\n  *r = &b;\n  r = &p;\n");
        printf("  *q = *q + c;\n  *r = q;\n  *p = *p - %d;\n  a = **r;\n\n", z_k);
    } else {
        printf("  int *p = &a, *q = &b, **r = &p;\n  *r = q;\n  *p = *q + %d;\n", z_k);
        printf("  r = &q;\n  *r = &c;\n  **r = a + *p;\n\n");
    }
    printf("P_NIVELES:   niveles del arbol, con la raiz en el nivel 1.\n");
    printf("P_POSTORDEN: tercera persona en el recorrido postorden.\n");
    printf("P_PASOS:     pasos de la ruta mas corta de %s a %s.\n\n", z_nom[z_ini], z_nom[z_fin]);
}
static void z_ej3(void) {
    Persona *ruta[MAX + 1];
    int i, j, k, n, bien = 1;
    printf("\nEjercicio 3. Ruta mas corta de %s a %s: ", z_nom[z_ini], z_nom[z_fin]);
    fflush(stdout);
    for (i = 0; i < MAX; i++)
        for (j = 0; j < MAX; j++) {
            int a = (z_ini + i) % MAX, b = (z_fin + j) % MAX, d = z_dist[a][b] == 99 ? -1 : z_dist[a][b];
            z_preparar();
            memset(ruta, 0, sizeof ruta);
            n = rutaMasCorta(z_gente[a], z_gente[b], ruta);
            if (i + j == 0) {
                for (k = 0; k <= n && k < MAX; k++) printf("%s ", z_indice(ruta[k]) == -1 ? "?" : ruta[k]->nombre);
                printf("(%d pasos)", n);
            }
            if (n != d) bien = 0;
            for (k = 0; bien && k <= n; k++) {
                int x = z_indice(ruta[k]);
                if (x == -1 || (k == 0 && x != a) || (k == n && x != b)) bien = 0;
                else if (k > 0 && !z_am[z_indice(ruta[k - 1])][x]) bien = 0;
            }
            for (k = 0; k < MAX; k++) if (z_gente[k]->visitado) bien = 0;
        }
    z_ok[3] = bien;
    printf("\n  %s\n", bien ? "Correcto." : "Pendiente: se comprueban todos los pares de personas y alguno falla.");
}
static void z_ej4(void) {
    Persona *lista[MAX + 1], *raiz = z_preparar();
    int i, n, m = 0, bien = 1;
    memset(lista, 0, sizeof lista);
    printf("\nEjercicio 4. Personas criticas: ");
    fflush(stdout);
    n = personasCriticas(raiz, lista);
    if (n < 0 || n > MAX) { n = 0; bien = 0; }
    for (i = 0; i < n; i++) {
        int x = z_indice(lista[i]);
        printf("%s ", x == -1 ? "?" : z_nom[x]);
        if (x == -1) { bien = 0; continue; }
        m |= 1 << x;
        if (i > 0 && z_indice(lista[i - 1]) != -1 && strcmp(lista[i - 1]->nombre, z_nom[x]) >= 0) bien = 0;
    }
    z_ok[4] = bien && m == z_criticas;
    printf("\n  %s\n", z_ok[4] ? "Correcto." : "Pendiente: faltan personas, sobran o no estan en orden alfabetico.");
}
static void z_ej5(void) {
    static const char *falla[5] = { "",
        "el arbol quedo incompleto, desordenado o con datos cambiados.",
        "el nodo dado de baja sigue enlazado en el arbol.",
        "la lista de contactos de alguien no quedo correcta.",
        "el valor devuelto no es el correcto." };
    Persona *raiz = z_preparar();
    int vivos = (1 << MAX) - 1, hijos, i, h, e;
    printf("\nEjercicio 5. Baja de personas:\n");
    fflush(stdout);
    e = darDeBaja(&raiz, "Zoe") != 0 ? 4 : z_estado(raiz, vivos);
    for (hijos = 2; hijos >= 0 && !e; hijos--) {
        for (i = 0; i < MAX; i++) {
            if (!(vivos >> i & 1)) continue;
            h = (z_gente[i]->izq != NULL) + (z_gente[i]->der != NULL);
            if (h == hijos) break;
        }
        if (i == MAX) continue;
        printf("  %s (%d %s)\n", z_nom[i], hijos, hijos == 1 ? "hijo" : "hijos");
        fflush(stdout);
        vivos &= ~(1 << i);
        if (darDeBaja(&raiz, z_nom[i]) != 1) e = 4;
        else e = z_estado(raiz, vivos);
    }
    z_ok[5] = !e;
    if (e) printf("  Pendiente: %s\n", falla[e]);
    else printf("  Correcto.\n");
}
int main(void) {
    int i, n, mal = 0, vistos = 0;
    const char *antes = NULL;
    Persona *raiz;

    if (MI_NUMERO <= 0) {
        printf("Escriba su nombre y su numero de lista en MI_NOMBRE y MI_NUMERO.\n");
        return 0;
    }
    z_generar(MI_NUMERO);
    z_enunciado();
    if (P_A == -1 || P_B == -1 || P_C == -1 || P_NIVELES == -1 || !*P_POSTORDEN || P_PASOS == -1) {
        printf("Complete las 6 respuestas de la Parte A y vuelva a ejecutar.\n");
        printf("La Parte B se habilita cuando todas tengan respuesta.\n");
        return 0;
    }
    z_aciertos += z_nota("P_A", P_A == z_finalA());
    z_aciertos += z_nota("P_B", P_B == z_finalB());
    z_aciertos += z_nota("P_C", P_C == z_finalC());
    z_aciertos += z_nota("P_NIVELES", P_NIVELES == z_niveles);
    z_aciertos += z_nota("P_POSTORDEN", z_igual(P_POSTORDEN, z_nom[z_post[2]]));
    z_aciertos += z_nota("P_PASOS", P_PASOS == z_dist[z_ini][z_fin]);
    z_anotar();

    for (i = 0; i < MAX; i++) {
        z_gente[i] = (Persona *)calloc(1, sizeof(Persona));
        strcpy(z_gente[i]->nombre, z_nom[i]);
    }
    printf("\nPARTE B: EJERCICIOS\n\nEjercicio 1. Construccion del arbol: ");
    raiz = construirArbol(z_gente, MAX);
    z_recorrer(raiz, (1 << MAX) - 1, &vistos, &antes, &mal);
    z_ok[1] = !mal && raiz == z_gente[0] && vistos == (1 << MAX) - 1;
    printf("%d de %d personas\n  %s\n", z_cuenta(vistos), MAX, z_ok[1] ? "Correcto." : "Pendiente: el arbol no contiene a todas las personas en orden.");

    printf("\nEjercicio 2. Difusion desde %s: ", z_nom[z_ini]);
    fflush(stdout);
    z_preparar();
    z_limite = 60;
    n = difundir(z_gente[z_ini]);
    z_limite = 8000;
    for (vistos = 0, i = 0; i < MAX; i++) if (z_gente[i]->visitado) vistos |= 1 << i;
    z_ok[2] = vistos == z_alcance(z_ini, -1) && n == z_cuenta(vistos);
    printf("\n  Valor devuelto: %d\n  %s\n", n, z_ok[2] ? "Correcto." : "Pendiente: las personas visitadas o el valor devuelto no son correctos.");

    z_ej3();
    z_ej4();
    z_ej5();
    z_terminar();
    return 0;
}
