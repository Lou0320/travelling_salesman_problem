#ifndef VECADJ_H
#define VECADJ_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define INF 9999

/* Structure d'un nœud  */
typedef struct noeudVecAdj {
    int sommet;
    int poids;
    struct noeudVecAdj *next;
} noeudVecAdj;

/* Structure de vecteur d'adjacence (tableau) */
typedef struct grapheV {
    int vertices;
    noeudVecAdj** vecteur;  // vecteur de listes chaînées
} grapheV;

/* Fonctions de gestion du graphe vecteur */
grapheV *new_grapheV(int n);
void free_grapheV(grapheV *grph);
void add_edge_weightV(grapheV *grph, int src, int but, int poids);
int is_edge_in_vecadj(grapheV *grph, int i, int j);
void print_adjmatrix(grapheV *grph);
grapheV *remplir_grapheV(int n);

#endif
