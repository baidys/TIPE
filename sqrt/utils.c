#include "sqrt.h"
#include <stdio.h>

// prend en paramètre le radicande (r) et le majorant (m)
// renvoie le plus grand beta tel que (2*r+beta)^2 - (2*r)^2 <= m (beta doit
// appartenir à l'ensemble des symboles de la base (ici b=2))
uint32_t betaSearch(uint32_t r, uint32_t m) { return ((r << 2) + 1) <= m; }

// prend en paramètre un entier n
// renvoie le nombre de paquets de 2 bits que l'on peut former dans n
int getPacketsNumber(uint32_t n) {
  int i = 1;
  while (n >> (i << 1) > 0) {
    i++;
  }
  return i;
}

// prend en paramètre un entier n 
// affiche son encodage par paquets de 2
void printPackets(uint32_t n) {
  int p = getPacketsNumber(n);
  uint32_t tmp;

  for (int i = 1; i <= p; i++) {
    tmp = n >> (2 * p - (2 * i));
    printBits(tmp);
    printf(" ");
    n -= tmp << (2 * p - (2 * i));
  }
}

// prend en paramètre un entier n 
// affiche son encodage
void printBits(uint32_t n) {
  if (n == 0) {
    putchar('0');
    return;
  }
  int start = 31;
  while (start > 0 && ((n >> start) & 1) == 0) {
    start--;
  }
  for (int i = start; i >= 0; i--) {
    putchar((n >> i) & 1 ? '1' : '0');
  }
}
