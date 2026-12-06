#ifndef RAMIFICACIONYPODA_H
#define RAMIFICACIONYPODA_H

#include "../MODULES-PX/datosUsar.h"

typedef long int NODOS_EXPLORADOS;

/*
 * Funciones de ramificacion y poda (MB-LIFO),  usan el vector usadas siempre.
 * Calculan la asignacion de maximo beneficio y la
 * muestran por pantalla junto con el numero de nodos explorados
 */
void Algoritmo_ramificacion_poda_Trivial(const int valoresB[B][B]);
void Algoritmo_ramificacion_poda_Precisa(const int valoresB[B][B]);

#endif
