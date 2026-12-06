#include <stdlib.h>
#include "./lista.h"


struct Celda {
  TIPOELEMENTO dato;
  struct Celda *sig;
};

void crearLista(TLISTA *l) { *l = NULL; }

int esListaVacia(TLISTA l) { return l == NULL; }

TPOSICION primeroLista(TLISTA l) { return l; }

TPOSICION siguienteLista(TLISTA l, TPOSICION p) {
  (void)l;//no se usa, pero se mantiene para mantener el TAD Lista
  return p->sig;
}

TIPOELEMENTO recuperarElementoLista(TLISTA l, TPOSICION p) {
  (void)l;
  return p->dato;
}

bool insertarElementoLista(TLISTA *l, TPOSICION p, TIPOELEMENTO e) {
  (void)p; // la LNV es una pila: siempre se inserta por el principio
  struct Celda *nueva = malloc(sizeof *nueva);
  if(nueva==NULL)return false;
  nueva->dato = e;
  nueva->sig = *l;
  *l = nueva;
  return true;
}

void suprimirElementoLista(TLISTA *l, TPOSICION p) {
  if (p == *l) {
    *l = p->sig;
  } else {
    struct Celda *ant = *l;
    while (ant->sig != p)
      ant = ant->sig;
    ant->sig = p->sig;
  }
  free(p);
}
