#ifndef PROJETFINAL_H
#define PROJETFINAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include "listeadj.h"
#include "vecadj.h"

/* Taille du graphe pour les tests */
#ifndef NB_NOEUDS
#define NB_NOEUDS 30
#endif

/* Structure pour représenter un cycle hamiltonien */
typedef struct {
    int* path;
    int length;
    int cost;
} HamiltonianCycle;

/* Fonction ancienne - compatibilité */
int* liste_hamiltonienne(grapheL *grph, int start);

/* Fonctions utilitaires */
int calculate_path_cost_L(grapheL *grph, int* path, int length);
int calculate_path_cost_V(grapheV *grph, int* path, int length);
HamiltonianCycle *new_hamiltonian_cycle(int length);
void free_hamiltonian_cycle(HamiltonianCycle *cycle);
void copy_cycle(HamiltonianCycle *dest, HamiltonianCycle *src);
void print_cycle(HamiltonianCycle *cycle);

/* Recherche avec backtracking pour un cycle hamiltonien */
HamiltonianCycle *find_hamiltonian_cycle_L(grapheL *grph, int start);
HamiltonianCycle *find_hamiltonian_cycle_V(grapheV *grph, int start);

/* Algorithmes d'optimisation */
HamiltonianCycle *twoopt_L(grapheL *grph, HamiltonianCycle *initial);
HamiltonianCycle *twoopt_V(grapheV *grph, HamiltonianCycle *initial);

HamiltonianCycle *lin_kernighan_L(grapheL *grph, HamiltonianCycle *initial);
HamiltonianCycle *lin_kernighan_V(grapheV *grph, HamiltonianCycle *initial);

#endif