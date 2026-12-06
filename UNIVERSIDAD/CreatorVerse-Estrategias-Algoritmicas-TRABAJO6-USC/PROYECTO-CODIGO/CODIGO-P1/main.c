#include "../MODULES-PX/imprimiTablaBeneficios.c"
#include "./backtracking.h"
#include <stdio.h>

int main() {
  printf("\n-PARTE1:BACKTRACKING-\n");

  PrintBenefitsTable();
  int opcion = -1;
  printf("--MENU--\n");
  printf("--OPCIONES--\n");
  printf("1-Sin vector Usadas\n");
  printf("2-Con vector Usadas\n");
  printf("Opcion:");
  scanf("%i", &opcion);
  printf("\n");
  if (opcion == 1) {
    Algoritmo_Backtracking_SinVector_Usadas();
  } else if (opcion == 2) {
    Algoritmo_Backtracking_ConVector_Usadas();
  }

  printf("\n--FIN--\n");
  return 0;
}