#ifndef BACKTRACKING_H
#define BACKTRACKING_H

#include "../MODULES-PX/datosUsar.h"

/**
 * Contadores de pasos del algoritmo. Una llamada a una funcion suma 1 a su
 * contador.
 * Criterio suma ademas 1 por cada comparacion del bucle que busca
 * actividades repetidas.
 */
typedef struct {
  long nodos;        // nodos que cumplen Criterio
  long criterio;     // pasos de Criterio (llamadas + comparaciones)
  long generar;      // llamadas a Generar
  long solucion;     // llamadas a Solucion
  long masHermanos;  // llamadas a MasHermanos
  long retroceder;   // llamadas a Retroceder
} Contadores;

/**
 *Funcion principal, version sin vector usadas. Genera la solucion de beneficio
 * maximo usando backtracking. Muestra todo por pantalla
 */
void Algoritmo_Backtracking_SinVector_Usadas();

/**
 *Funcion principal, version con vector usadas. Genera la solucion de beneficio
 * maximo usando backtracking. Muestra todo por pantalla
 */
void Algoritmo_Backtracking_ConVector_Usadas();
#endif
