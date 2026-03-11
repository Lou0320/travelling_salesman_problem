#include "listeadj.h"

/* Crée un noeud de liste d'adjacence */
noeudListeAdj *new_noeudListeAdj(int but, int poids){
    noeudListeAdj *noeud = malloc(sizeof(*noeud));
    noeud->but = but;
    noeud->poids = poids;
    noeud->suivant = NULL;
    return noeud;
}

/* Fonction qui détermine si une liste d'adjacence est vide*/
int is_empty_adjlist(ListeAdj L){
    return L.head == NULL;
}

/* Fonction qui crée un grapheL vide à n sommets. */
grapheL *new_grapheL(int n){
    grapheL *grph = malloc(sizeof(*grph));
    grph->vertices = n;
    grph->array = (ListeAdj*) malloc(n * sizeof(struct ListeAdj));
    for (int i = 0; i < n; ++i)
        grph->array[i].head = NULL;
    return grph;
}

/* Libération d'un graphe */
void free_graphL(grapheL *grph) {
    for (int i = 0; i < grph->vertices; i++) {
        noeudListeAdj *courant = grph->array[i].head;
        while (courant != NULL) {
            noeudListeAdj *tmp = courant;
            courant = courant->suivant;
            free(tmp); 
        }
    }
    free(grph->array);
    free(grph);
}

/* Ajout d'une arête pondérée */
void add_edge_weightL(grapheL *grph, int src, int but, int poids){
    if (poids == 0)
        return;
    noeudListeAdj *noeud = new_noeudListeAdj(but, poids);
    noeud->suivant = grph->array[src].head;
    grph->array[src].head = noeud;
}

/* Fonction qui teste si il y a une arête de i vers j dans le graphe,
renvoie le poids de l'arête si oui et 0 sinon. */
int is_edge_in_adjlist(grapheL *grph,int i,int j){
    noeudListeAdj *n = grph->array[i].head;
    while (n != NULL) {
        if (n->but == j)
            return n->poids;
        n = n->suivant;
    }
    return 0;
}

/* Affichage des listes d'adjacence d'un graphe */
void print_adjlist(struct grapheL* grph){
    int v;
    for (v = 0; v < grph->vertices; v++) {
        noeudListeAdj* temp = grph->array[v].head;
        printf("\n Liste d'adjacence de %d : \n head ", v);
        while (temp != NULL){
            printf("-> (%d, %d)", temp->but, temp->poids);
            temp = temp->suivant;
        }
        printf("\n");
    }
}

/* Génération d'un graphe aléatoire, avec un certain taux de 0. */
grapheL *remplir_grapheL(int n){
    grapheL *grph = new_grapheL(n);
    int i, j;
    float taux = 0.7; // Taux de remplissage souhaité (augmenté à 70%)
    srand(time(NULL));
    for (i = 0; i < n; i++){
        for (j = 0; j < n; j++){
            if (i != j) {  // Pas de boucles sur soi-même
                float v = (float)rand() / RAND_MAX;
                if (v < taux) {
                    int poids = 1 + (int)(49.0 * v);  // Poids entre 1 et 50
                    add_edge_weightL(grph, i, j, poids);
                }
            }
        }
    }
    return grph;
}