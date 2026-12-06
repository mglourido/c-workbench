#include "../MODULES-PX/imprimiTablaBeneficios.c"
#include "./ramificacionYpoda.h"
#include <stdio.h>

int main() {
  printf("\n-PARTE2:RAMIFICACION Y PODA-\n");

  PrintBenefitsTable();

  int opcion = -1;
  printf("--MENU--\n");
  printf("--OPCIONES--\n");
  printf("1-Estimacion precisa\n");
  printf("2-Estimacion trivial\n");
  printf("Opcion:");
  scanf("%i", &opcion);
  printf("\n");
  if (opcion == 1) {
    Algoritmo_ramificacion_poda_Precisa(VALORESB);
  } else if (opcion == 2) {
    Algoritmo_ramificacion_poda_Trivial(VALORESB);
  }

  printf("\n--FIN--\n");
  return 0;
}