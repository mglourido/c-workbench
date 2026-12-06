#ifndef LISTA_H
#define LISTA_H

#include "../MODULES-PX/datosUsar.h"
#include <stdbool.h>
/* Nodo del arbol de ramificacion y poda (el tamano es B, ver datosUsar.h) */
typedef struct {
  int n;            // (opcional) número de nodo
  int tupla[B];     // solución parcial del nodo
  int nivel;        // nivel del nodo
  int bact;         // beneficio actual
  int usadas[B];    // vector de actividades asignadas (valores 0 o 1)
  float CI, BE, CS; // cota inferior, beneficio estimado, cota superior
} TIPOELEMENTO;
typedef TIPOELEMENTO NODO; // Para usar el nombre nodo en RyP

/* TAD lista enlazada. La posicion NULL es el fin de la lista*/
typedef struct Celda *TPOSICION;
typedef TPOSICION TLISTA;

void crearLista(TLISTA *l);
int esListaVacia(TLISTA l);
/*devuelve NULL si la lista esta vacia */
TPOSICION primeroLista(TLISTA l);
TPOSICION siguienteLista(TLISTA l, TPOSICION p);
TIPOELEMENTO recuperarElementoLista(TLISTA l, TPOSICION p);
/* Inserta e al principio de la lista (LIFO); p se mantiene por el TAD lista*/
bool insertarElementoLista(TLISTA *l, TPOSICION p, TIPOELEMENTO e);
void suprimirElementoLista(TLISTA *l, TPOSICION p);

#endif
