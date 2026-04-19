#include "root.h"
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>

// prend en paramètre un entier x et un entier n
// renvoie la partie entière de la racine n-ième de x,
// ainsi que la valeur du majorant à la fin de l'exécution (passage par adresse)
uint32_t potenceEntier(uint32_t x, uint32_t n, uint32_t* mr) {
  assert(mr != NULL);
  int p = getPacketsNumber(x,n); // voir docstring de getPacketsNumber
  uint32_t m = 0; // initialisation du majorant (c'est le "reste")
  uint32_t r = 0; // initialisation du radicande (valeur de la racine au cours du calcul)
  uint32_t currentPacket; // initialisation du paquet courant 
  uint32_t beta; // initialisation de beta (voir docstring de searchBeta) 
  uint32_t betaCalc; // initialisation de betaCalc (voir docstring de searchBeta)

  for (int i = 1; i <= p; i++) {
    currentPacket = x >> (n * p - (n * i));
    m += currentPacket; // on fait "descendre" le paquet actuel
			
    beta = betaSearch(r, m, n, &betaCalc); // on détermine beta et on sauvegarde le valeur de soustraction
			     
    m = (m - betaCalc) << n; // soustraction puis décalage de 2 bits (pour laisser la place au prochain paquet)
    r = (r << 1) + beta; // mise à jour du radicande

    x -= currentPacket << (n * p - (n * i)); // on retire le paquet courant de n (on passe au paquet suivant)
  }

  *mr = m; 
  return r;
}

// prend en paramètre un entier x et un entier n
// renvoie la partie entière de la racine n-ième de x,
// ainsi que la partie décimale de sa racine n-ième (passage par adresse)
uint32_t potenceComplet(uint32_t x, uint32_t n, int p, uint32_t* d) {
  assert(d != NULL);

  uint32_t m;
  uint32_t r = potenceEntier(x,n, &m); // on récupère le majorant et le radicande pour continuer le calcul
  uint32_t re = r; // on sauvegarde le résultat de la partie entière de la racine carrée de n
  uint32_t beta;
  uint32_t betaCalc;

  for (int i = 1; i <= p; i++) {
    beta = betaSearch(r, m, n, &betaCalc); // on détermine beta

    m = (m - betaCalc) << n; // soustraction puis décalage de 2 bits (pour laisser la place au prochain paquet)

    r = (r << 1) + beta; // mise à jour du radicande
  }

  *d = r - (re << p); // on renvoie le la partie uniquement décimale
  // erreur à corriger : si la partie décimale commence par un ou plusieurs 0, ils sont tronqués
  return re;
}


