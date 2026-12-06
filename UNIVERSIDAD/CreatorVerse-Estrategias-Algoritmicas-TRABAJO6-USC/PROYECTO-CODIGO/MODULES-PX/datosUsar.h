/*
ENTRADA GENERALIZADA DE LOS DATOS A USAR
EN VEZ DE USAR UN CSV Y HACER CÓDIGO QUE LO ADAPTE,
SE COMPILA CON LOS VALORES QUE QUEREMOS USAR
*/

#ifndef DATOSUSAR_H
#define DATOSUSAR_H

#ifndef B
#define B 3 // la tabla es cuadrada (n:creadores m:actividades, B=m)
#endif

//ejemplos del guion que se tienen que probar
#ifndef DATOS_BENEFICIOS
#if B == 3
#define DATOS_BENEFICIOS {{11, 17, 8}, {9, 7, 6}, {13, 15, 16}}
#elif B == 7
#define DATOS_BENEFICIOS                                                       \
  {{11, 17, 8, 16, 20, 14, 9},                                                 \
   {9, 7, 6, 12, 15, 18, 18},                                                  \
   {13, 15, 16, 12, 16, 18, 19},                                               \
   {21, 24, 28, 17, 26, 20, 22},                                               \
   {10, 14, 12, 11, 15, 13, 16},                                               \
   {12, 20, 19, 13, 22, 17, 20},                                               \
   {7, 21, 13, 5, 34, 9, 11}}
#endif
#endif
//pasar la matriz generada al iniciar a una matriz que sea usable
static const int VALORESB[B][B] = DATOS_BENEFICIOS;

#endif
