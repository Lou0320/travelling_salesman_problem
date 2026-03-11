#ifndef LISTE_H
#define LISTE_H
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define INF 9999


/* Structure de liste d'adjacence */
typedef struct noeudListeAdj{
    int but;
    int poids;
    struct noeudListeAdj* suivant;
} noeudListeAdj;


typedef struct ListeAdj{
   struct noeudListeAdj* head;
} ListeAdj;


typedef struct grapheL{
    int vertices;
    struct ListeAdj* array;
} grapheL;


int is_empty_adjlist(ListeAdj L);
noeudListeAdj *new_noeudListeAdj(int but, int poids);
grapheL *new_grapheL(int n);
void free_graphL(grapheL *grph);
void add_edge_weightL(grapheL *grph, int src, int but, int poids);
int is_edge_in_adjlist(grapheL *grph,int i,int j);
void print_adjlist(struct grapheL* grph);
grapheL *remplir_grapheL(int n);

#endif