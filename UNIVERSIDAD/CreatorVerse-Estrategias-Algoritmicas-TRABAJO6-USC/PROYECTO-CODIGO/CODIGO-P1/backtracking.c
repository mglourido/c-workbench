#include "./backtracking.h"
#include <stdbool.h>
#include <stdio.h>

/*DEFINIR FUNCIONES PRIVADAS */
static void Generar(int *s, int *bact, int nivel, Contadores *c);
static bool MasHermanos(int *s, int nivel, Contadores *c);
static bool Solucion(int *s, int nivel, Contadores *c);
static bool Criterio(int *s, int nivel, Contadores *c);
static void Retroceder(int *s, int *bact, int *nivel, Contadores *c);

static void Generar_Usadas(int *s, int *usada, int *bact, int nivel,
                           Contadores *c);
static bool Solucion_Usadas(int *s, int *usada, int nivel, Contadores *c);
static bool Criterio_Usadas(int *s, int *usada, int nivel, Contadores *c);
static void Retroceder_Usadas(int *s, int *usada, int *bact, int *nivel,
                              Contadores *c);

static void ImprimirResultado(int tipoAlgo, int *soa, int voa, Contadores c);

/*FUNCIONES PUBLICAS */
void Algoritmo_Backtracking_SinVector_Usadas() {
  printf("\nALGORITMO BACKTRACKING SIN VECTOR USADAS\n");

  int s[B];   // actividad asignada a cada creador
  int soa[B]; // mejor solucion encontrada (siempre habra una solucion)

  int nivel = 0, bact = 0,
      voa = -1; // nivel = 0 da lo mismo que = 1; voa= -1 es como =-infinito
                // para nuestros datos de entrada
  Contadores c = {0, 0, 0, 0, 0, 0};

  for (int i = 0; i < B; i++) {
    s[i] = -1;
    soa[i] = -1;
  }

  while (nivel >= 0) {
    Generar(s, &bact, nivel, &c);
    bool esSolucion = Solucion(s, nivel, &c);
    if (esSolucion && bact > voa) {
      voa = bact;
      for (int i = 0; i < B; i++)
        soa[i] = s[i];
    }

    if (Criterio(s, nivel, &c) && nivel < B - 1) {
      nivel++;
    } else {
      while (nivel >= 0 && !MasHermanos(s, nivel, &c))
        Retroceder(s, &bact, &nivel, &c);
    }
  }

  ImprimirResultado(1, soa, voa, c);
}
void Algoritmo_Backtracking_ConVector_Usadas() {
  printf("\nALGORITMO BACKTRACKING CON VECTOR USADAS\n");

  int usada[B] = {0}; // vector que indica que tareas ya estan asignadas

  int s[B];   // actividad asignada a cada creador
  int soa[B]; // mejor solucion encontrada (siempre habra una solucion)

  int nivel = 0, bact = 0,
      voa = -1; // nivel = 0 da lo mismo que = 1; voa= -1 es como =-infinito
                // para nuestros datos de entrada
  Contadores c = {0, 0, 0, 0, 0, 0};

  for (int i = 0; i < B; i++) {
    s[i] = -1;
    soa[i] = -1;
  }

  while (nivel >= 0) {
    Generar_Usadas(s, usada, &bact, nivel, &c);
    bool esSolucion = Solucion_Usadas(s, usada, nivel, &c);
    if (esSolucion && bact > voa) {
      voa = bact;
      for (int i = 0; i < B; i++)
        soa[i] = s[i];
    }

    if (Criterio_Usadas(s, usada, nivel, &c) && nivel < B - 1) {
      nivel++;
    } else {
      while (nivel >= 0 && !MasHermanos(s, nivel, &c))
        Retroceder_Usadas(s, usada, &bact, &nivel, &c);
    }
  }

  ImprimirResultado(0, soa, voa, c);
}
/*FUNCIONES PRIVADAS */
static void Generar(int *s, int *bact, int nivel, Contadores *c) {
  c->generar++;
  if (s[nivel] != -1)
    *bact -= VALORESB[nivel][s[nivel]];
  s[nivel]++;
  *bact += VALORESB[nivel][s[nivel]];
}
static void Generar_Usadas(int *s, int *usada, int *bact, int nivel,
                           Contadores *c) {
  c->generar++;
  if (s[nivel] != -1) {
    usada[s[nivel]]--;
    *bact -= VALORESB[nivel][s[nivel]];
  }
  s[nivel]++;
  usada[s[nivel]]++;
  *bact += VALORESB[nivel][s[nivel]];
}

static bool MasHermanos(int *s, int nivel, Contadores *c) {
  c->masHermanos++;
  return (s[nivel] < B - 1);
}

static bool Solucion(int *s, int nivel, Contadores *c) {
  c->solucion++;
  return (nivel == B - 1 && Criterio(s, nivel, c));
}

static bool Solucion_Usadas(int *s, int *usada, int nivel, Contadores *c) {
  c->solucion++;
  return (nivel == B - 1 && Criterio_Usadas(s, usada, nivel, c));
}

static bool Criterio(int *s, int nivel, Contadores *c) {
  c->criterio++;
  for (int i = 0; i < nivel; i++) {
    c->criterio++;
    if (s[i] == s[nivel])
      return false;
  }
  c->nodos++;
  return true;
}
static bool Criterio_Usadas(int *s, int *usada, int nivel, Contadores *c) {
  c->criterio++;
  if (usada[s[nivel]] != 1)
    return false;
  c->nodos++;
  return true;
}

static void Retroceder(int *s, int *bact, int *nivel, Contadores *c) {
  c->retroceder++;
  if (s[*nivel] != -1)
    *bact -= VALORESB[*nivel][s[*nivel]];
  s[*nivel] = -1;
  (*nivel)--;
}
static void Retroceder_Usadas(int *s, int *usada, int *bact, int *nivel,
                              Contadores *c) {
  c->retroceder++;
  if (s[*nivel] != -1)
    *bact -= VALORESB[*nivel][s[*nivel]];
  usada[s[*nivel]]--;
  s[*nivel] = -1;
  (*nivel)--;
}

/*
 *funcion para imprimir los resultados de los algoritmos
 *@param tipoAlgo indica si uso el vector usada
 */
static void ImprimirResultado(int tipoAlgo, int *soa, int voa, Contadores c) {
  const char TP_ALGO[2][3] = {"SI", "NO"};
  printf("\n---SOLUCION OPTIMA (creador -> actividad)---\n");
  for (int i = 0; i < B; i++)
    printf("  creador: %d -> actividad: %d\n", i + 1, soa[i] + 1);
  printf("BENEFICIO: %d\n", voa);

  printf("\nn | usadas | nodos visitados | Criterio | Generar | Solucion | "
         "MasHermanos | "
         "Retroceder\n");
  printf("%d | %s | %ld | %ld | %ld | %ld | %ld | %ld \n", B, TP_ALGO[tipoAlgo],
         c.nodos, c.criterio, c.generar, c.solucion, c.masHermanos,
         c.retroceder);
}