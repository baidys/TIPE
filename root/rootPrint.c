#include "root.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
  if (argc != 4) {
    fprintf(stderr,
            "paramètres incorrects. \nexemple de commande : ./exe 67 3 4 "
            "\npour obtenir la racine cubique de 67 avec 4 décimales\n");
  } else {
    tests();
    uint32_t x = atoi(argv[1]);
    uint32_t n = atoi(argv[2]);
    int p = atoi(argv[3]);

    printf("encodage de %d : ", x);
    printPackets(x, n);
    printf("\n");

    uint32_t d;
    uint32_t res = potenceCompletPrint(x, n, p, &d);

    printf("------------------------------\n\n");
    printf("résultat : ");
    printBits(res);
    printf(".");
    printBits(d);
    printf("\n");
  }
  return 0;
}

uint32_t potenceEntierPrint(uint32_t x, uint32_t n, uint32_t* mr) {
  assert(mr != NULL);
  int p = getPacketsNumber(x, n);
  uint32_t m = 0;
  uint32_t r = 0;
  uint32_t currentPacket;
  uint32_t beta;
  uint32_t betaCalc;

  for (int i = 1; i <= p; i++) {
    currentPacket = x >> (n * p - (n * i));
    m += currentPacket;
    beta = betaSearch(r, m, n, &betaCalc);

    printf("paquet courant : ");
    printBits(currentPacket);
    printf(" | majorant : ");
    printBits(m);
    printf(" | beta : ");
    printBits(beta);

    m = (m - betaCalc) << n;
    r = (r << 1) + beta;

    printf(" | r : ");
    printBits(r);
    printf("\n");

    x -= currentPacket << (n * p - (n * i));
  }

  *mr = m;
  return r;
}

uint32_t potenceCompletPrint(uint32_t x, uint32_t n, int p, uint32_t* d) {
  assert(d != NULL);

  printf("\n");
  printf("calcul de la partie entière : \n");
  printf("------------------------------\n");

  uint32_t m;
  uint32_t r = potenceEntierPrint(x, n, &m);
  uint32_t re = r;
  uint32_t beta;
  uint32_t betaCalc;

  printf("------------------------------\n\n");
  printf("calcul de la partie décimale : \n");
  printf("------------------------------\n");

  for (int i = 1; i <= p; i++) {
    beta = betaSearch(r, m, n, &betaCalc);

    m = (m - betaCalc) << n;

    r = (r << 1) + beta;

    printf("| majorant : ");
    printBits(m);
    printf(" | beta : ");
    printBits(beta);
    printf(" | r: ");
    printBits(r);
    printf("\n");
  }

  *d = r - (re << p);
  return re;
}

// tests
void tests() {
  uint32_t d;
  assert(potenceComplet(0, 2, 2, &d) == 0);
  assert(potenceComplet(1, 2, 2, &d) == 1);
  assert(potenceComplet(4, 2, 2, &d) == 2);
  assert(potenceComplet(9, 2, 2, &d) == 3);
  assert(potenceComplet(16, 2, 2, &d) == 4);
  assert(potenceComplet(25, 2, 2, &d) == 5);
  assert(potenceComplet(100, 2, 2, &d) == 10);
  assert(potenceComplet(8, 3, 2, &d) == 2);
  assert(potenceComplet(27, 3, 2, &d) == 3);
  assert(potenceComplet(64, 3, 2, &d) == 4);
  assert(potenceComplet(125, 3, 2, &d) == 5);
  assert(potenceComplet(16, 4, 2, &d) == 2);
  assert(potenceComplet(81, 4, 2, &d) == 3);
  assert(potenceComplet(7, 1, 2, &d) == 7);
  assert(potenceComplet(2, 2, 0, &d) == 1);
  assert(potenceComplet(3, 2, 0, &d) == 1);
  assert(potenceComplet(10, 2, 0, &d) == 3);
  assert(potenceComplet(2, 3, 0, &d) == 1);
  assert(potenceComplet(2, 2, 1, &d) == 1);
  assert(potenceComplet(2, 2, 2, &d) == 1);
  assert(potenceComplet(2, 2, 3, &d) == 1);
  assert(potenceComplet(2, 2, 4, &d) == 1);
  assert(potenceComplet(3, 2, 1, &d) == 1);
  assert(potenceComplet(3, 2, 2, &d) == 1);
  assert(potenceComplet(3, 2, 3, &d) == 1);
  assert(potenceComplet(10, 2, 1, &d) == 3);
  assert(potenceComplet(10, 2, 2, &d) == 3);
  assert(potenceComplet(10, 2, 3, &d) == 3);
  assert(potenceComplet(5, 2, 2, &d) == 2);
  assert(potenceComplet(2, 3, 1, &d) == 1);
  assert(potenceComplet(2, 3, 2, &d) == 1);
  assert(potenceComplet(2, 3, 3, &d) == 1);
  assert(potenceComplet(10, 3, 1, &d) == 2);
  assert(potenceComplet(10, 3, 2, &d) == 2);
  assert(potenceComplet(10, 3, 3, &d) == 2);
  assert(potenceComplet(9, 3, 2, &d) == 2);
  assert(potenceComplet(10, 4, 1, &d) == 1);
  assert(potenceComplet(10, 4, 2, &d) == 1);
  assert(potenceComplet(10, 4, 3, &d) == 1);

  printf("Tous les tests ont réussi\n\n");
}
