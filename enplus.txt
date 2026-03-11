#include "main.h"

//Pour éviter de perdre du temps :
//Ajoute une arête dans les deux sens dans un graphe liste d’adjacence, pour représenter un graphe non orienté.
void add_undirected_edgeL(grapheL *g, int u, int v, int w) {
    add_edge_weightL(g, u, v, w);
    add_edge_weightL(g, v, u, w);
}

//Ajoute une arête dans les deux sens dans un graphe vecteur d’adjacence, pour représenter un graphe non orienté.
void add_undirected_edgeV(grapheV *g, int u, int v, int w) {
    add_edge_weightV(g, u, v, w);
    add_edge_weightV(g, v, u, w);
}

int main() {
    printf("I) Test simple : 5 sommets\n");

    grapheL *grphL_simple = malloc(sizeof(*grphL_simple));
    grphL_simple->vertices = 5;
    grphL_simple->array = malloc(5 * sizeof(ListeAdj));
    for (int i = 0; i < 5; i++) grphL_simple->array[i].head = NULL;

    grapheV *grphV_simple = new_grapheV(5);

    // --- arrêtes :
    add_undirected_edgeL(grphL_simple, 0, 1, 10);
    add_undirected_edgeL(grphL_simple, 1, 2, 10);
    add_undirected_edgeL(grphL_simple, 2, 3, 10);
    add_undirected_edgeL(grphL_simple, 3, 4, 10);
    add_undirected_edgeL(grphL_simple, 4, 0, 10);

    add_undirected_edgeV(grphV_simple, 0, 1, 10);
    add_undirected_edgeV(grphV_simple, 1, 2, 10);
    add_undirected_edgeV(grphV_simple, 2, 3, 10);
    add_undirected_edgeV(grphV_simple, 3, 4, 10);
    add_undirected_edgeV(grphV_simple, 4, 0, 10);

    // diagonales pour un meileur chemin
    add_undirected_edgeL(grphL_simple, 0, 2, 3);
    add_undirected_edgeL(grphL_simple, 2, 1, 2);
    add_undirected_edgeL(grphL_simple, 1, 3, 2);
    add_undirected_edgeL(grphL_simple, 3, 0, 3); 
    add_undirected_edgeL(grphL_simple, 2, 4, 2);

    add_undirected_edgeV(grphV_simple, 0, 2, 3);
    add_undirected_edgeV(grphV_simple, 2, 1, 2);
    add_undirected_edgeV(grphV_simple, 1, 3, 2);
    add_undirected_edgeV(grphV_simple, 3, 0, 3);
    add_undirected_edgeV(grphV_simple, 2, 4, 2);


    // mauvais cycle de base mais qui est bien hamiltonian
    int bad_path[5] = {0,1,2,3,4};

    HamiltonianCycle *initial_L = new_hamiltonian_cycle(5);
    memcpy(initial_L->path, bad_path, 5*sizeof(int));
    initial_L->cost = calculate_path_cost_L(grphL_simple, initial_L->path, 5);

    HamiltonianCycle *copy_L = new_hamiltonian_cycle(5);
    copy_cycle(copy_L, initial_L);
    HamiltonianCycle *cycle_2opt_L = twoopt_L(grphL_simple, copy_L);

    copy_L = new_hamiltonian_cycle(5);
    copy_cycle(copy_L, initial_L);
    HamiltonianCycle *cycle_lk_L = lin_kernighan_L(grphL_simple, copy_L);

    HamiltonianCycle *initial_V = new_hamiltonian_cycle(5);
    memcpy(initial_V->path, bad_path, 5*sizeof(int));
    initial_V->cost = calculate_path_cost_V(grphV_simple, initial_V->path, 5);

    HamiltonianCycle *copy_V = new_hamiltonian_cycle(5);
    copy_cycle(copy_V, initial_V);
    HamiltonianCycle *cycle_2opt_V = twoopt_V(grphV_simple, copy_V);

    copy_V = new_hamiltonian_cycle(5);
    copy_cycle(copy_V, initial_V);
    HamiltonianCycle *cycle_lk_V = lin_kernighan_V(grphV_simple, copy_V);

    printf("Liste : initial=%d, 2-opt=%d, LK=%d\n", initial_L->cost, cycle_2opt_L->cost, cycle_lk_L->cost);
    printf("Vecteur : initial=%d, 2-opt=%d, LK=%d\n", initial_V->cost, cycle_2opt_V->cost, cycle_lk_V->cost);

    printf("Liste LK path: ");
    for(int i=0;i<5;i++) printf("%d ", cycle_lk_L->path[i]);
    printf("\n");

    printf("Vecteur LK path: ");
    for(int i=0;i<5;i++) printf("%d ", cycle_lk_V->path[i]);
    printf("\n");

    free_hamiltonian_cycle(initial_L);
    free_hamiltonian_cycle(cycle_2opt_L);
    free_hamiltonian_cycle(cycle_lk_L);

    free_hamiltonian_cycle(initial_V);
    free_hamiltonian_cycle(cycle_2opt_V);
    free_hamiltonian_cycle(cycle_lk_V);

    free_graphL(grphL_simple);
    free_grapheV(grphV_simple);

    return 0;
}
