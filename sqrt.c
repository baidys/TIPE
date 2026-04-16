#include "sqrt.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
  if (argc != 3) {
    fprintf(stderr, "paramètres incorrects. \nexemple de commande : ./exe 6 7 "
                    "\npour obtenir la racine de 6 avec 7 décimales\n");
  } else {
    tests();
    uint32_t n = atoi(argv[1]);
    int p = atoi(argv[2]);

    printf("encodage de %d : ", n);
    printPackets(n);
    printf("\n");

    uint32_t d;
    uint32_t res = potenceCompletPrint(n, p, &d);

    printf("------------------------------\n\n");
    printf("résultat : ");
    printBits(res);
    printf(".");
    printBits(d);
    printf("\n");
  }
  return 0;
}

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
// renvoie la partie entière de la racine carrée de n,
// ainsi que la valeur du majorant à la fin de l'exécution (passage par adresse)
uint32_t potenceEntierPrint(uint32_t n, uint32_t* mr) {
  int p = getPacketsNumber(n);
  uint32_t m = 0;
  uint32_t r = 0;
  uint32_t currentPacket;
  uint32_t beta;

  for (int i = 1; i <= p; i++) {
    currentPacket = n >> (2 * p - (2 * i));
    m += currentPacket;
    beta = betaSearch(r, m);

    m = (m - ((r << 2) + 1) * beta) << 2;
    r = (r << 1) + beta;

    printf("paquet courant : ");
    printBits(currentPacket);
    printf(" | majorant : ");
    printBits(m);
    printf(" | beta : ");
    printBits(beta);
    printf(" | r : ");
    printBits(r);
    printf("\n");

    n -= currentPacket << (2 * p - (2 * i));
  }

  *mr = m;
  return r;
}

// prend en paramètre un entier n
// renvoie la partie entière de la racine carrée de n,
// ainsi que la partie décimale de sa racine carrée (passage par adresse)
uint32_t potenceCompletPrint(uint32_t n, int p, uint32_t* d) {
  assert(*d == 0);
  assert(d != NULL);

  printf("\n");
  printf("calcul de la partie entière : \n");
  printf("------------------------------\n");
  uint32_t m;
  uint32_t r = potenceEntierPrint(n, &m);
  uint32_t re = r;
  uint32_t beta;

  printf("------------------------------\n\n");
  printf("calcul de la partie décimale : \n");
  printf("------------------------------\n");

  for (int i = 1; i <= p; i++) {
    beta = betaSearch(r, m);

    m = (m - ((r << 2) + 1) * beta) << 2;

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

// prend en paramètre un entier n
// renvoie la partie entière de la racine carrée de n,
// ainsi que la valeur du majorant à la fin de l'exécution (passage par adresse)
uint32_t potenceEntier(uint32_t n, uint32_t* mr) {
  assert(mr != NULL);
  int p = getPacketsNumber(n); // voir docstring de getPacketsNumber
  uint32_t m = 0; // initialisation du majorant (c'est le "reste")
  uint32_t r = 0; // initialisation du radicande (valeur de la racine au cours du calcul)
  uint32_t currentPacket; // initialisation du paquet courant 
  uint32_t beta; // initialisation de beta (voir docstring de searchBeta) 

  for (int i = 1; i <= p; i++) {
    currentPacket = n >> (2 * p - (2 * i));
    m += currentPacket; // on fait "descendre le paquet actuel"
    beta = betaSearch(r, m); // on détermine beta
			     
    m = (m - ((r << 2) + 1) * beta) << 2; // soustraction puis multiplication par 2 (pour laisser la place au prochain paquet)
    r = (r << 1) + beta; // mise à jour du radicande

    n -= currentPacket << (2 * p - (2 * i)); // on retire le paquet courant de n (on passe au paquet suivant)
  }

  *mr = m; 
  return r;
}

// prend en paramètre un entier n
// renvoie la partie entière de la racine carrée de n,
// ainsi que la partie décimale de sa racine carrée (passage par adresse)
uint32_t potenceComplet(uint32_t n, int p, uint32_t* d) {
  assert(*d == 0);
  assert(d != NULL);

  uint32_t m;
  uint32_t r = potenceEntierPrint(n, &m); // on récupère le majorant et le radicande pour continuer le calcul
  uint32_t re = r; // on sauvegarde le résultat de la partie entière de la racine carrée de n
  uint32_t beta;

  for (int i = 1; i <= p; i++) {
    beta = betaSearch(r, m); // on détermine beta

    m = (m - ((r << 2) + 1) * beta) << 2; // soustraction puis multiplication par 2 (pour laisser la place au prochain paquet)

    r = (r << 1) + beta; // mise à jour du radicande
  }

  *d = r - (re << p); // on renvoie le la partie uniquement décimale
  // erreur à corriger : si la partie décimale commence par un ou plusieurs 0, ils sont tronqués
  return re;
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

void tests() {
    assert(betaSearch(0, 0) == 0);      
    assert(betaSearch(0, 0) == 0);
    assert(betaSearch(1, 0) == 0);      
    assert(betaSearch(5, 20) == 0);     
    assert(betaSearch(10, 40) == 0);    
    assert(betaSearch(0, 1) == 1);      
    assert(betaSearch(1, 5) == 1);      
    assert(betaSearch(2, 9) == 1);      
    assert(betaSearch(3, 13) == 1);     
    assert(betaSearch(10, 41) == 1);    
    assert(betaSearch(100, 401) == 1);  
    assert(betaSearch(0, 0) == 0);
    assert(betaSearch(1, 4) == 0);         
    assert(betaSearch(2, 8) == 0);      
    assert(betaSearch(3, 12) == 0);     
    assert(betaSearch(10, 40) == 0);    
    assert(betaSearch(1000000, 4000000) == 0);   
    assert(betaSearch(1000000, 4000001) == 1);
    printf("Tous les tests de betaSearch ont réussi\n");

    uint32_t d;
    assert(potenceEntier(0,&d) == 0);
    assert(potenceEntier(1,&d) == 1);
    assert(potenceEntier(2,&d) == 1);
    assert(potenceEntier(3,&d) == 1);
    assert(potenceEntier(4,&d) == 2);
    assert(potenceEntier(5,&d) == 2);
    assert(potenceEntier(8,&d) == 2);
    assert(potenceEntier(9,&d) == 3);
    assert(potenceEntier(10,&d) == 3);
    assert(potenceEntier(15,&d) == 3);
    assert(potenceEntier(16,&d) == 4);
    assert(potenceEntier(25,&d) == 5);
    assert(potenceEntier(36,&d) == 6);
    assert(potenceEntier(49,&d) == 7);
    assert(potenceEntier(64,&d) == 8);
    assert(potenceEntier(81,&d) == 9);
    assert(potenceEntier(100,&d) == 10);
    assert(potenceEntier(24,&d) == 4);
    assert(potenceEntier(26,&d) == 5);
    assert(potenceEntier(48,&d) == 6);
    assert(potenceEntier(50,&d) == 7);
    assert(potenceEntier(80,&d) == 8);
    assert(potenceEntier(82,&d) == 9);
    assert(potenceEntier(99,&d) == 9);
    assert(potenceEntier(101,&d) == 10);
    assert(potenceEntier(120,&d) == 10);
    assert(potenceEntier(121,&d) == 11);
    assert(potenceEntier(122,&d) == 11);
    printf("Tous les tests de potenceEntier ont réussi\n");

    printf("Tous les tests ont réussi\n\n");
}
