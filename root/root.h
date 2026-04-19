#include <stdint.h>

// fonctions "auxiliaire"
uint32_t betaSearch(uint32_t r, uint32_t m, uint32_t n, uint32_t* res);
void printPackets(uint32_t x, uint32_t n);
int getPacketsNumber(uint32_t x, uint32_t n);
uint32_t power(uint32_t x, uint32_t n);

// /fonctions principales (version affichage, non commentée)
uint32_t potenceEntier(uint32_t x, uint32_t n, uint32_t* mr);
uint32_t potenceCompletPrint(uint32_t x, uint32_t n, int p, uint32_t* d);

// Fonctions principales (version sans affichage, commentée)
uint32_t potenceEntier(uint32_t x, uint32_t n, uint32_t* mr);
uint32_t potenceComplet(uint32_t x, uint32_t n, int p, uint32_t* d);

// fonctions "outils"
void tests();
void printPackets(uint32_t x, uint32_t n);
void printBits(uint32_t x);
