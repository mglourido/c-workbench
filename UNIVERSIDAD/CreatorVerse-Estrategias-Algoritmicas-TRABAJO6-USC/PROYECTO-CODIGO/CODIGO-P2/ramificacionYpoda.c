#include "./ramificacionYpoda.h"
#include "./lista.h"
#include <stdio.h>
#include <stdlib.h>

enum { PRECISA = 0, TRIVIAL = 1 };

/*DEFINIR FUNCIONES PRIVADAS */
/*funcion que ejecuta el algoritmo de ramificacion y poda*/
static void RamificacionYPoda(int tipoPrecision, const int valoresB[B][B]);

// Cota inferior de raíz
static int CI_trivial(NODO *raiz);
// Cota superior de raíz (trivial o precisa)
static int CS_trivial(NODO *raiz, int *maxB, const int valoresB[B][B]);
// devuelve el beneficio máximo de toda la tabla
static int _BuscarMaximo(const int valoresB[B][B]);

static int CI_precisa(NODO *raiz, const int valoresB[B][B]);
static int CS_precisa(NODO *raiz, const int valoresB[B][B]);
// Beneficio estimado de la raíz
static int BE(NODO *raiz);

// determina si x es solucion
static int solucion(NODO x);
// Devuelve nodo según estrategia MB-LIFO y lo elimina de la lista
static NODO seleccionar(TLISTA *LNV);

// devuelve el valor maximas visualizaciones
static int _MaximosActividades(NODO x, const int valoresB[B][B]);
// calcula la solucion voraz cuando CI==CS
static NODO _SolAsignacionVoraz(NODO x, NODOS_EXPLORADOS *nNodos,
                                  const int valoresB[B][B]);
// llama a las funciones de CS,CI,BE segun precision
static void Valores_cotas_beneficio_nodo(int tipoPrecision, NODO *raiz,
                                         int *maxB, const int valoresB[B][B]);
// inserta un elemento en LVN, si falla-> muestra los resultados actuales y
// detiene el programa
static void InsertarElementosLista_security(TLISTA *LNV, NODO raiz, NODO s,
                                            NODOS_EXPLORADOS nNodos,
                                            NODOS_EXPLORADOS nExtraidos);
// mostrar los resultados del algoritmo
static void ImprimirResultados(NODO s, NODOS_EXPLORADOS nNodos,
                               NODOS_EXPLORADOS nExtraidos);
// imprime la línea de un nodo: número y cotas
static void ImprimirNodo(NODO x);
/*FUNCIONES PUBLICAS*/
void Algoritmo_ramificacion_poda_Trivial(const int valoresB[B][B]) {
  RamificacionYPoda(TRIVIAL, valoresB);
}
void Algoritmo_ramificacion_poda_Precisa(const int valoresB[B][B]) {
  RamificacionYPoda(PRECISA, valoresB);
}

/*FUNCIONES PRIVADAS*/

static void RamificacionYPoda(int tipoPrecision, const int valoresB[B][B]) {
  NODOS_EXPLORADOS nNodos = 0;
  NODOS_EXPLORADOS nExtraidos = 0; // nodos extraídos de la LNV
  TLISTA LNV;                      // Lista de nodos vivos
  NODO raiz, x, y,
      s;         // Nodos raíz, seleccionado (x), hijo de x (y) y solución (s)
  float C = 0;   // Variable de poda
  int maxB = -1; // Máximo de la tabla

  // Inicialización nodo raíz
  raiz.bact = 0;   // No hay asignaciones. Beneficio acumulado es 0
  raiz.nivel = -1; // Primer nivel del árbol
  for (int i = 0; i < B; i++) {
    raiz.tupla[i] = -1; // tupla de solución sin actividades asignadas
    raiz.usadas[i] = 0; // todas las actividades están sin asignar
  }
  Valores_cotas_beneficio_nodo(tipoPrecision, &raiz, &maxB, valoresB);
  raiz.n = ++nNodos;

  s = raiz;
  s.bact = -1;
  C = raiz.CI;

  printf("\n----------- RAMIFICACION Y PODA -----------\n\n");
  printf("---------- RESULTADOS CON ESTIMACIONES %s ----------\n",
         tipoPrecision == TRIVIAL ? "TRIVIALES" : "PRECISAS");
  printf("Nodos explorados con estimaciones %s:\n",
         tipoPrecision == TRIVIAL ? "triviales" : "precisas");

  crearLista(&LNV);
  InsertarElementosLista_security(&LNV, raiz, s, nNodos, nExtraidos);
  ImprimirNodo(raiz);
  printf(" -->entra en LNV\n");

  while (!esListaVacia(LNV)) {
    x = seleccionar(&LNV);
    nExtraidos++;
    if (x.CS > C) {
      printf("Ramifico nodo %d\n", x.n);
      for (int i = 0; i < B; i++) { // PARA CADA HIJO y DE x
        if (x.usadas[i])// NODO NO VÁLIDO
          continue;
        y = x;
        y.nivel++;
        y.tupla[y.nivel] = i; // Actividad 'i' a creador 'nivel'
        y.usadas[i] = 1;
        y.bact = x.bact + valoresB[y.nivel][i];
        Valores_cotas_beneficio_nodo(tipoPrecision, &y, &maxB, valoresB);
        y.n = ++nNodos;
        ImprimirNodo(y);

        // CS >= C : C puede venir de la CI de un nodo, y esa
        // solución voraz solo se guarda aquí
        if (tipoPrecision == PRECISA && !solucion(y) && y.CS >= C &&
            y.CS == y.CI) {
          y = _SolAsignacionVoraz(y, &nNodos, valoresB);
          if (y.bact > s.bact) { // el nodo es mejor solución que la actual
            s = y;
            if (s.bact > C)
              C = s.bact;
            printf(" -->es solucion voraz\n");
            continue; // terminé la búsqueda por esta rama
          }
        }

        if (solucion(y) && y.bact > s.bact) {
          s = y;
          if (s.bact > C)
            C = s.bact;
          printf(" -->es solucion\n");
        } else if (!solucion(y) && y.CS > C) {
          InsertarElementosLista_security(&LNV, y, s, nNodos, nExtraidos);
          if (y.CI > C)
            C = y.CI;
          printf(" -->entra en LNV\n");
        } else {
          printf(" -->no entra en LNV\n");
        }
      }
    } else if (tipoPrecision == PRECISA && x.CS == C && x.CS == x.CI) {
      // el nodo x seleccionado es solución voraz
      printf("Nodo %d es solucion voraz\n", x.n);
      y = _SolAsignacionVoraz(x, &nNodos, valoresB);
      if (y.bact > s.bact)
        s = y;
    } else {
      printf("Podo nodo %d\n", x.n);
    }
  }

  printf("\nLNV VACIA\n");
  ImprimirResultados(s, nNodos, nExtraidos);
}

static void InsertarElementosLista_security(TLISTA *LNV, NODO raiz, NODO s,
                                            NODOS_EXPLORADOS nNodos,
                                            NODOS_EXPLORADOS nExtraidos) {
  if (!insertarElementoLista(LNV, primeroLista(*LNV), raiz)) {
    printf("\n\n!ERROR DE MEMORIA: NO SE PUDO INSERTAR %i\n", raiz.n);
    ImprimirResultados(s, nNodos, nExtraidos);
    exit(EXIT_FAILURE);
  }
}
static void Valores_cotas_beneficio_nodo(int tipoPrecision, NODO *raiz,
                                         int *maxB, const int valoresB[B][B]) {
  if (tipoPrecision == TRIVIAL) {
    CI_trivial(raiz);
    CS_trivial(raiz, maxB, valoresB);
  } else {
    CI_precisa(raiz, valoresB);
    CS_precisa(raiz, valoresB);
  }
  BE(raiz);
}
// CI trivial: beneficio acumulado hasta el momento
static int CI_trivial(NODO *raiz) {
  raiz->CI = raiz->bact;
  return raiz->CI;
}
// CS trivial: las asignaciones restantes valen el máximo global de la tabla
static int CS_trivial(NODO *raiz, int *maxB, const int valoresB[B][B]) {
  if (*maxB == -1) // solo se busca en la primera llamada
    *maxB = _BuscarMaximo(valoresB);
  raiz->CS = raiz->bact + (B - raiz->nivel - 1) * *maxB;
  return raiz->CS;
}

static int _BuscarMaximo(const int valoresB[B][B]) {
  int maximo = valoresB[0][0];
  for (int i = 0; i < B; i++)
    for (int j = 0; j < B; j++)
      if (valoresB[i][j] > maximo)
        maximo = valoresB[i][j];
  return maximo;
}

// CI precisa: beneficio acumulado + asignación voraz sin repetir actividades
static int CI_precisa(NODO *raiz, const int valoresB[B][B]) {
  raiz->CI = _SolAsignacionVoraz(*raiz, NULL, valoresB).bact;
  return raiz->CI;
}
// CS precisa: beneficio acumulado + máximos de cada fila, aunque se repitan
static int CS_precisa(NODO *raiz, const int valoresB[B][B]) {
  raiz->CS = raiz->bact + _MaximosActividades(*raiz, valoresB);
  return raiz->CS;
}

static int _MaximosActividades(NODO x, const int valoresB[B][B]) {
  int bacum = 0;
  // i= x.nivel + 1 para no volver a revisar valores
  for (int i = x.nivel + 1; i < B; i++) {
    int Bmax = -1; // beneficio máximo de la fila entre las actividades libres
    for (int j = 0; j < B; j++)
      if (!x.usadas[j] && valoresB[i][j] > Bmax)
        Bmax = valoresB[i][j];
    bacum += Bmax;
  }
  return bacum;
}

// BE: punto medio entre la cota inferior y la superior
static int BE(NODO *raiz) {
  raiz->BE = (raiz->CI + raiz->CS) / 2;
  return raiz->BE;
}

// x es solución si tiene una actividad asignada en todos los niveles y
// ninguna actividad se repite
static int solucion(NODO x) {
  if (x.nivel != B - 1)
    return 0;

  int vistas[B] = {0};
  for (int i = 0; i < B; i++) {
    int a = x.tupla[i];
    if (a < 0 || a >= B || vistas[a])
      return 0;
    vistas[a] = 1;
  }
  return 1;
}

// selecciona el Nodo siguiendo MB-LIFO
static NODO seleccionar(TLISTA *LNV) {
  TPOSICION mejor = primeroLista(*LNV);
  float BEmejor = recuperarElementoLista(*LNV, mejor).BE;

  for (TPOSICION p = siguienteLista(*LNV, mejor); p != NULL;
       p = siguienteLista(*LNV, p)) {
    float BEp = recuperarElementoLista(*LNV, p).BE;
    if (BEp > BEmejor) {
      mejor = p;
      BEmejor = BEp;
    }
  }

  NODO x = recuperarElementoLista(*LNV, mejor);
  suprimirElementoLista(LNV, mejor);
  return x;
}

static NODO _SolAsignacionVoraz(NODO x, NODOS_EXPLORADOS *nNodos,
                                  const int valoresB[B][B]) {

  for (int i = x.nivel + 1; i < B; i++) {
    int Bmax =
        -1; // Para cada fila, beneficio máximo entre las actividades no usadas
    int tmax = -1; // Para cada nivel, actividad no usada de mayor beneficio

    for (int j = 0; j < B; j++) {
      if (!x.usadas[j] && valoresB[i][j] > Bmax) {
        Bmax =
            valoresB[i][j]; // Se guarda el beneficio asociado a la asignación
        tmax = j;           // Se guarda actividad con beneficio máximo
      }
    }
    x.tupla[i] = tmax;
    x.usadas[tmax] = 1;
    x.bact += Bmax;
    if (nNodos != NULL)
      x.n = ++*nNodos;
  }
  x.nivel = B - 1; // Necesario para que después pueda verificarse como solución
  return x;
}
static void ImprimirNodo(NODO x) {
  printf("\tNodo %3d:\tCI=%.0f BE=%.1f CS=%.0f", x.n, x.CI, x.BE, x.CS);
}

static void ImprimirResultados(NODO s, NODOS_EXPLORADOS nNodos,
                               NODOS_EXPLORADOS nExtraidos) {
  if (s.bact >= 0) { // s.bact == -1: aún no se ha encontrado solución
    printf("\nTareas asignadas:\n");
    for (int i = 0; i < B; i++)
      printf("\tTrabajador %d --> Tarea %d\n", i + 1, s.tupla[i] + 1);
  }
  printf("Beneficio optimo=%d\n", s.bact);
  printf("Numero de nodos explorados (cotas calculadas y asignaciones "
         "voraces): %ld\n",
         nNodos);
  printf("Nodos extraidos de la LNV: %ld\n", nExtraidos);
}