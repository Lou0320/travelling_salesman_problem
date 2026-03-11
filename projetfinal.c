#include "projetfinal.h"

/* Calcule le coût total d'un chemin dans un graphe liste */
int calculate_path_cost_L(grapheL *grph, int* path, int length) {
    int cost = 0;
    for (int i = 0; i < length - 1; i++) {
        int from = path[i];
        int to = path[i + 1];
        int edge_cost = is_edge_in_adjlist(grph, from, to);
        if (edge_cost == 0) {
            return -1; // Chemin invalide
        }
        cost += edge_cost;
    }
    // Ajouter le retour au point de départ pour fermer le cycle
    int edge_cost = is_edge_in_adjlist(grph, path[length - 1], path[0]);
    if (edge_cost == 0) {
        return -1;
    }
    cost += edge_cost;
    return cost;
}

/* Calcule le coût total d'un chemin dans un graphe vecteur */
int calculate_path_cost_V(grapheV *grph, int* path, int length) {
    int cost = 0;
    for (int i = 0; i < length - 1; i++) {
        int from = path[i];
        int to = path[i + 1];
        int edge_cost = is_edge_in_vecadj(grph, from, to);
        if (edge_cost == 0) {
            return -1; // Chemin invalide
        }
        cost += edge_cost;
    }
    // Ajouter le retour au point de départ
    int edge_cost = is_edge_in_vecadj(grph, path[length - 1], path[0]);
    if (edge_cost == 0) {
        return -1;
    }
    cost += edge_cost;
    return cost;
}

/* Crée une nouvelle structure de cycle hamiltonien */
HamiltonianCycle *new_hamiltonian_cycle(int length) {
    HamiltonianCycle *cycle = malloc(sizeof(*cycle));
    cycle->path = malloc(length * sizeof(int));
    cycle->length = length;
    cycle->cost = 0;
    return cycle;
}

/* Libère une structure de cycle hamiltonien */
void free_hamiltonian_cycle(HamiltonianCycle *cycle) {
    if (cycle) {
        free(cycle->path);
        free(cycle);
    }
}

/* Copie un cycle hamiltonien */
void copy_cycle(HamiltonianCycle *dest, HamiltonianCycle *src) {
    dest->length = src->length;
    dest->cost = src->cost;
    memcpy(dest->path, src->path, src->length * sizeof(int));
}

/* Affiche un cycle hamiltonien */
void print_cycle(HamiltonianCycle *cycle) {
    printf("Chemin : ");
    for (int i = 0; i < cycle->length; i++) {
        printf("%d ", cycle->path[i]);
    }
    printf("-> %d", cycle->path[0]);
    printf(" | Coût : %d\n", cycle->cost);
}

/* Fonction ancienne - compatibilité */
int* liste_hamiltonienne(grapheL *grph, int start) {
    int* chemin = malloc(NB_NOEUDS * sizeof(int));
    int* visite = calloc(NB_NOEUDS, sizeof(int));
    if (!chemin || !visite) return NULL;
    int courant = start;
    chemin[0] = courant;
    visite[courant] = 1;
    for (int etape = 1; etape < NB_NOEUDS; etape++) {
        noeudListeAdj* voisin = grph->array[courant].head;
        int prochain = -1;
        while (voisin) {
            if (!visite[voisin->but]) {
                prochain = voisin->but;
                break;
            }
            voisin = voisin->suivant;
        }
        if (prochain == -1) {
            free(chemin);
            free(visite);
            return NULL;
        }
        chemin[etape] = prochain;
        visite[prochain] = 1;
        courant = prochain;
    }
    free(visite);
    return chemin;
}

/* Heuristique glouton pour le graphe liste */
/* Fonction auxiliaire pour DFS - backtracking pour graphe liste */
static int dfs_hamiltonian_L(grapheL *grph, int current, int count, int* path, int* visited, int start) {
    if (count == grph->vertices) {
        if (is_edge_in_adjlist(grph, current, start) > 0) {
            return 1;
        }
        return 0;
    }
    
    noeudListeAdj* neighbor = grph->array[current].head;
    while (neighbor) {
        if (!visited[neighbor->but]) {
            visited[neighbor->but] = 1;
            path[count] = neighbor->but;
            
            if (dfs_hamiltonian_L(grph, neighbor->but, count + 1, path, visited, start)) {
                return 1;
            }
            
            visited[neighbor->but] = 0;
        }
        neighbor = neighbor->suivant;
    }
    
    return 0;
}

/* Recherche avec backtracking pour un cycle hamiltonien - graphe liste */
HamiltonianCycle *find_hamiltonian_cycle_L(grapheL *grph, int start) {
    HamiltonianCycle *cycle = new_hamiltonian_cycle(grph->vertices);
    int* visited = calloc(grph->vertices, sizeof(int));
    
    cycle->path[0] = start;
    visited[start] = 1;
    
    if (dfs_hamiltonian_L(grph, start, 1, cycle->path, visited, start)) {
        cycle->cost = calculate_path_cost_L(grph, cycle->path, cycle->length);
        free(visited);
        return cycle;
    }
    
    free(visited);
    free_hamiltonian_cycle(cycle);
    return NULL;
}

/* Fonction auxiliaire pour DFS - backtracking pour graphe vecteur */
static int dfs_hamiltonian_V(grapheV *grph, int current, int count, int* path, int* visited, int start) {
    if (count == grph->vertices) {
        if (is_edge_in_vecadj(grph, current, start) > 0) {
            return 1;
        }
        return 0;
    }
    
    for (int j = 0; j < grph->vertices; j++) {
        if (!visited[j] && is_edge_in_vecadj(grph, current, j) > 0) {
            visited[j] = 1;
            path[count] = j;
            
            if (dfs_hamiltonian_V(grph, j, count + 1, path, visited, start)) {
                return 1;
            }
            
            visited[j] = 0;
        }
    }
    
    return 0;
}

/* Recherche avec backtracking pour un cycle hamiltonien - graphe vecteur */
HamiltonianCycle *find_hamiltonian_cycle_V(grapheV *grph, int start) {
    HamiltonianCycle *cycle = new_hamiltonian_cycle(grph->vertices);
    int* visited = calloc(grph->vertices, sizeof(int));
    
    cycle->path[0] = start;
    visited[start] = 1;
    
    if (dfs_hamiltonian_V(grph, start, 1, cycle->path, visited, start)) {
        cycle->cost = calculate_path_cost_V(grph, cycle->path, cycle->length);
        free(visited);
        return cycle;
    }
    
    free(visited);
    free_hamiltonian_cycle(cycle);
    return NULL;
}

/* Algorithme 2-opt pour graphe liste */
HamiltonianCycle *twoopt_L(grapheL *grph, HamiltonianCycle *initial) {
    HamiltonianCycle *current = new_hamiltonian_cycle(initial->length);
    copy_cycle(current, initial);
    
    int improved = 1;
    
    while (improved) {
        improved = 0;
        
        for (int i = 0; i < current->length - 2; i++) {
            for (int j = i + 2; j < current->length; j++) {
                int xi = current->path[i];
                int xi1 = current->path[i + 1];
                int xj = current->path[j];
                int xj1 = current->path[(j + 1) % current->length];
                
                int d_xi_xi1 = is_edge_in_adjlist(grph, xi, xi1);
                int d_xj_xj1 = is_edge_in_adjlist(grph, xj, xj1);
                int d_xi_xj = is_edge_in_adjlist(grph, xi, xj);
                int d_xi1_xj1 = is_edge_in_adjlist(grph, xi1, xj1);
                
                if (d_xi_xi1 > 0 && d_xj_xj1 > 0 && d_xi_xj > 0 && d_xi1_xj1 > 0) {
                    if (d_xi_xi1 + d_xj_xj1 > d_xi_xj + d_xi1_xj1) {
                        int left = i + 1;
                        int right = j;
                        while (left < right) {
                            int temp = current->path[left];
                            current->path[left] = current->path[right];
                            current->path[right] = temp;
                            left++;
                            right--;
                        }
                        int new_cost = calculate_path_cost_L(grph, current->path, current->length);
                        if (new_cost > 0 && new_cost < current->cost) {
                            improved = 1;
                            current->cost = new_cost;
                        } else {
                            left = i + 1;
                            right = j;
                            while (left < right) {
                                int temp = current->path[left];
                                current->path[left] = current->path[right];
                                current->path[right] = temp;
                                left++;
                                right--;
                            }
                        }
                    }
                }
            }
        }
    }
    
    free_hamiltonian_cycle(initial);
    return current;
}

/* Algorithme 2-opt pour graphe vecteur */
HamiltonianCycle *twoopt_V(grapheV *grph, HamiltonianCycle *initial) {
    HamiltonianCycle *current = new_hamiltonian_cycle(initial->length);
    copy_cycle(current, initial);
    
    int improved = 1;
    
    while (improved) {
        improved = 0;
        
        for (int i = 0; i < current->length - 2; i++) {
            for (int j = i + 2; j < current->length; j++) {
                int xi = current->path[i];
                int xi1 = current->path[i + 1];
                int xj = current->path[j];
                int xj1 = current->path[(j + 1) % current->length];
                
                int d_xi_xi1 = is_edge_in_vecadj(grph, xi, xi1);
                int d_xj_xj1 = is_edge_in_vecadj(grph, xj, xj1);
                int d_xi_xj = is_edge_in_vecadj(grph, xi, xj);
                int d_xi1_xj1 = is_edge_in_vecadj(grph, xi1, xj1);
                
                if (d_xi_xi1 > 0 && d_xj_xj1 > 0 && d_xi_xj > 0 && d_xi1_xj1 > 0) {
                    if (d_xi_xi1 + d_xj_xj1 > d_xi_xj + d_xi1_xj1) {
                        int left = i + 1;
                        int right = j;
                        while (left < right) {
                            int temp = current->path[left];
                            current->path[left] = current->path[right];
                            current->path[right] = temp;
                            left++;
                            right--;
                        }
                        int new_cost = calculate_path_cost_V(grph, current->path, current->length);
                        if (new_cost > 0 && new_cost < current->cost) {
                            improved = 1;
                            current->cost = new_cost;
                        } else {
                            left = i + 1;
                            right = j;
                            while (left < right) {
                                int temp = current->path[left];
                                current->path[left] = current->path[right];
                                current->path[right] = temp;
                                left++;
                                right--;
                            }
                        }
                    }
                }
            }
        }
    }
    
    free_hamiltonian_cycle(initial);
    return current;
}

HamiltonianCycle *lin_kernighan_L(grapheL *grph, HamiltonianCycle *initial) {
    HamiltonianCycle *best = new_hamiltonian_cycle(initial->length);
    copy_cycle(best, initial);

    int improved = 1;

    while (improved) {
        improved = 0;
        for (int i = 0; i < best->length - 2; i++) {
            for (int j = i + 2; j < best->length; j++) {
                int xi = best->path[i];
                int xi1 = best->path[i + 1];
                int xj = best->path[j];
                int xj1 = best->path[(j + 1) % best->length];

                int d_xi_xi1 = is_edge_in_adjlist(grph, xi, xi1);
                int d_xj_xj1 = is_edge_in_adjlist(grph, xj, xj1);
                int d_xi_xj = is_edge_in_adjlist(grph, xi, xj);
                int d_xi1_xj1 = is_edge_in_adjlist(grph, xi1, xj1);

                if (d_xi_xi1 > 0 && d_xj_xj1 > 0 && d_xi_xj > 0 && d_xi1_xj1 > 0) {
                    if (d_xi_xi1 + d_xj_xj1 > d_xi_xj + d_xi1_xj1) {
                        // Effectuer le swap
                        int left = i + 1, right = j;
                        while (left < right) {
                            int temp = best->path[left];
                            best->path[left] = best->path[right];
                            best->path[right] = temp;
                            left++; right--;
                        }
                        int new_cost = calculate_path_cost_L(grph, best->path, best->length);
                        if (new_cost > 0 && new_cost < best->cost) {
                            best->cost = new_cost;
                            improved = 1; // on continue la recherche
                        }
                    }
                }
            }
        }
    }

    free_hamiltonian_cycle(initial);
    return best;
}

/* Algorithme Lin-Kernighan simplifié pour graphe vecteur */
HamiltonianCycle *lin_kernighan_V(grapheV *grph, HamiltonianCycle *initial) {
    HamiltonianCycle *best = new_hamiltonian_cycle(initial->length);
    copy_cycle(best, initial);

    int improved = 1;

    while (improved) {
        improved = 0;
        for (int i = 0; i < best->length - 2; i++) {
            for (int j = i + 2; j < best->length; j++) {
                int xi = best->path[i];
                int xi1 = best->path[i + 1];
                int xj = best->path[j];
                int xj1 = best->path[(j + 1) % best->length];

                int d_xi_xi1 = is_edge_in_vecadj(grph, xi, xi1);
                int d_xj_xj1 = is_edge_in_vecadj(grph, xj, xj1);
                int d_xi_xj = is_edge_in_vecadj(grph, xi, xj);
                int d_xi1_xj1 = is_edge_in_vecadj(grph, xi1, xj1);

                if (d_xi_xi1 > 0 && d_xj_xj1 > 0 && d_xi_xj > 0 && d_xi1_xj1 > 0) {
                    if (d_xi_xi1 + d_xj_xj1 > d_xi_xj + d_xi1_xj1) {
                        // Effectuer le swap
                        int left = i + 1, right = j;
                        while (left < right) {
                            int temp = best->path[left];
                            best->path[left] = best->path[right];
                            best->path[right] = temp;
                            left++; right--;
                        }
                        int new_cost = calculate_path_cost_V(grph, best->path, best->length);
                        if (new_cost > 0 && new_cost < best->cost) {
                            best->cost = new_cost;
                            improved = 1; // continuer la recherche d'amélioration
                        }
                    }
                }
            }
        }
    }

    free_hamiltonian_cycle(initial);
    return best;
}
