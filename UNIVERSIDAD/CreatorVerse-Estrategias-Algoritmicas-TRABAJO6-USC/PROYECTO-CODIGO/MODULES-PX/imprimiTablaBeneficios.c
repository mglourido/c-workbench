#include "./imprimiTablaBeneficios.h"
#include <stdio.h>

void PrintBenefitsTable() {
  printf("\nTABLA DE BENEFICIOS INTRODUCIDA\n");
  for (int i = 0; i < B; i++) {
    for (int j = 0; j < B; j++) {
      printf("|");
      char numeroMostrar[] = "";
      printf("%d", VALORESB[i][j]);
    }
    printf("\n");
  }
  printf("\nTABLA-CUADRADA-NxN: %ix%i \n", B, B);
  printf("La tabla puede contener %i valores\n", B * B);
  printf("----------------");
  printf("\n\n");
}