#include "root.h"
#include <stdio.h>

// prend en paramètre le radicande (r), le majorant (m), et un entier n
// renvoie le plus grand beta tel que (2*r+beta)^n - (2*r)^n <= m (beta doit
// appartenir à l'ensemble des symboles de la base (ici b=2)) ainsi que la
// valeur de (2*r+beta)^n - (2*r)^n avec le beta correspondant (passage par adresse)
uint32_t betaSearch(uint32_t r, uint32_t m, uint32_t n, uint32_t* res) {
  uint32_t tmp = power((r << 1) + 1, n) - power(r << 1, n);
  if (tmp <= m) {
    *res = tmp;
    return 1;
  } else {
    *res = 0;
    return 0;
  }
}

// prend en paramètre un entier x et un entier n
// renvoie le nombre de paquets de n bits que l'on peut former dans x
int getPacketsNumber(uint32_t x, uint32_t n) {
  int i = 1;
  while (x >> (n * i) > 0) {
    i++;
  }
  return i;
}

// prend en paramètre un entier x et un entier n
// affiche l'encodage de n par paquets de n
void printPackets(uint32_t x, uint32_t n) {
  int p = getPacketsNumber(x, n);
  uint32_t tmp;

  for (int i = 1; i <= p; i++) {
    tmp = x >> (n * p - (n * i));
    printBits(tmp);
    printf(" ");
    x -= tmp << (n * p - (n * i));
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

// prend en paramètre un entier x et un entier n
// renvoie x^n
uint32_t power(uint32_t x, uint32_t n) {
  uint32_t acc = 1;
  while (n > 0) {
    if (n % 2 == 1)
      acc = acc * x;
    x *= x;
    n /= 2;
  }
  return acc;
}
