#include "vecadj.h"

/* Crée un graphe vecteur vide à n sommets */
grapheV *new_grapheV(int n) {
    grapheV *grph = malloc(sizeof(*grph));
    grph->vertices = n;
    grph->vecteur = (noeudVecAdj**) calloc(n, sizeof(noeudVecAdj*));
    for (int i = 0; i < n; i++) {
        grph->vecteur[i] = NULL;
    }
    return grph;
}

/* Libération d'un graphe vecteur */
void free_grapheV(grapheV *grph) {
    for (int i = 0; i < grph->vertices; i++) {
        noeudVecAdj *current = grph->vecteur[i];
        while (current != NULL) {
            noeudVecAdj *temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(grph->vecteur);
    free(grph);
}

/* Ajout d'une arête pondérée */
void add_edge_weightV(grapheV *grph, int src, int but, int poids) {
    if (poids == 0 || src < 0 || src >= grph->vertices || but < 0 || but >= grph->vertices)
        return;
    
    noeudVecAdj *nouveau = malloc(sizeof(noeudVecAdj));
    nouveau->sommet = but;
    nouveau->poids = poids;
    nouveau->next = grph->vecteur[src];
    grph->vecteur[src] = nouveau;
}

/* Test si il y a une arrête de i vers j, renvoie le poids */
int is_edge_in_vecadj(grapheV *grph, int i, int j) {
    if (i < 0 || i >= grph->vertices || j < 0 || j >= grph->vertices)
        return 0;
    
    noeudVecAdj *current = grph->vecteur[i];
    while (current != NULL) {
        if (current->sommet == j)
            return current->poids;
        current = current->next;
    }
    return 0;
}

/* Affichage du vecteur d'adjacence */
void print_adjmatrix(grapheV *grph) {
    printf("\nVecteur d'adjacence :\n");
    for (int i = 0; i < grph->vertices; i++) {
        printf("%d : ", i);
        noeudVecAdj *current = grph->vecteur[i];
        while (current != NULL) {
            printf("%d(%d) ", current->sommet, current->poids);
            current = current->next;
        }
        printf("\n");
    }
}

/* Génération d'un graphe aléatoire avec un certain taux de remplissage */
grapheV *remplir_grapheV(int n) {
    grapheV *grph = new_grapheV(n);
    float taux = 0.7; // Taux de remplissage souhaité (à 70%)
    srand(time(NULL) + 1);  // Seed différent pour avoir une variété
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j) {  // Pas de boucles sur soi-même
                float v = (float)rand() / RAND_MAX;
                if (v < taux) {
                    int poids = 1 + (int)(49.0 * v);  // Poids entre 1 et 50
                    add_edge_weightV(grph, i, j, poids);
                }
            }
        }
    }
    return grph;
}
