#ifndef FONCTIONS_H_INCLUDED
#define FONCTIONS_H_INCLUDED
#include "types.h"

/**
 * entrée f: FILE*
 * entrée/sortie bus_la_variable: Bus
 * pré-cond: le fichier f ne doit pas être NULL
 * post-cond: remplir_bus contient les informartions d'un trajet
 * auteur principal: Flora JIN
 */
Bus remplir_bus(FILE* f,Bus bus_la_variable);

/**
 * entrée f: FILE*
 * entrée/sortie bus_la_variable: Bus
 * pré-cond: le fichier f ne doit pas être NULL
 * post-cond: les informations des passagers sont rentre dans bus_la_variable
 * auteur principal: Flora JIN
 */
Bus remplir_passager_in_bus(FILE* f, Bus bus_la_variable);

/**
 * entrée f: FILE*
 * entrée n: int
 * entrée/sortie tab_bus: tableau de bus de taille n
 * pré-cond: n > 0, le fichier f ne doit pas être NULL
 * post-cond: le tableau est rempli
 * auteur principal: Flora JIN
 */
void remplir_tab_bus(FILE* f,int n,Bus tab_bus[n]);


/**
 * entrée x, y: Date
 * sortie: un entier
 * pré-cond: x et y correspondent à une date
 * post-cond: renvoie la difference de jours entre x et y
 * auteur principal: Flora JIN
 */
int date_cmp(Date x, Date y);

/**
 * entrée/sortie chaine: [char]
 * post-cond: substitution du premier caractère '\n' par '\0'
 * auteur principal: Nicolas OYEZ
 */
void enlever_retour_chariot(char chaine[]);

/**
 * entrée chaine: [char]
 * sortie verif: int
 * post-cond: verif = 0 si la chaine ne contient pas que des lettres sinon renvoie 1
 * auteur principal: Nicolas OYEZ
 */
int verif_chaine(char chaine[]);

/**
 * entrée n: int
 * entrée/sortie tab_bus: tableau de bus de taille n
 * pré-cond: n > 0
 * post-cond: Le tableau est trié par ville de départ et par date de départ
 * auteur principal: Flora JIN
 */
void tri_insertion_villeDepart_dateDepart(int n, Bus tab_bus[n]);

/**
 * entrée n: int, tab_bus: tableau de bus de taille n
 * sortie i: int
 * pré-cond: n > 0
 * post-cond: renvois la position dans le tableau du bus recherché
 * auteur principal: Nicolas OYEZ
 */
int chercher_bus(int n, Bus tab_bus[n]);

/**
 * entrée bus_la_variable: Bus
 * sortie id_client: int
 * pré-cond: bus_la_variable.nb_passagers > 0
 * post-cond: renvois l'entier rentrer par l'utilisateur
 * auteur principal: Nicolas OYEZ
 */
int chercher_client(Bus bus_la_variable);

/**
 * entrée n: int
 * entrée tab_bus: tableau de bus de taille n
 * pré-cond: n > 0
 * post-cond: affiche les informations des trajets
 * auteur principal: Nicolas OYEZ
 */
void affichage_trajets(int n, Bus tab_bus[n]);

/**
 * entrée n: int
 * entrée tab_bus: tableau de bus de taille n
 * pré-cond: n > 0
 * post-cond: affiche les informations du trajet et des passagers du bus demandé
 * auteur principal: Nicolas OYEZ
 */
void affiche_traj_numbus(int n,Bus tab_bus[n]);

/**
 * entrée n: int
 * entrée tab_bus: tableau de bus de taille n
 * pré-cond: n > 0
 * post-cond: affiche les informations des trajets trie par ville de depart et par date de depart
 * auteur principal: Nicolas OYEZ
 */
void affichage_trie_trajet(int n, Bus tab_bus[n]);

/**
 * entrée n: int
 * entrée/sortie tab_bus: tableau de bus de taille n
 * pré-cond: n > 0
 * post-cond: Rajoute le client souhaite
 * auteur principal: Nicolas OYEZ
 */
void add_client(int n, Bus tab_bus[n]);

/**
 * entrée n: int
 * entrée/sortie tab_bus: tableau de bus de taille n
 * pré-cond: n > 0
 * post-cond: Supprime le client souhaite
 * auteur principal: Nicolas OYEZ
 */
void suppr_client(int n, Bus tab_bus[n]);

/**
 * entrée n: int
 * entrée/sortie tab_bus: tableau de bus de taille n
 * pré-cond: n > 0
 * post-cond: Modifie le client souhaite
 * auteur principal: Nicolas OYEZ
 */
void modif_info_client(int n, Bus tab_bus[n]);

/**
 * entrée n: int
 * entrée/sortie tab_bus: tableau de bus de taille n
 * pré-cond: n > 0
 * post-cond: Sauvegarde les modifications dans un nouveau fichier
 * auteur principal: Flora JIN
 */
void sauvegarder(int n, Bus tab_bus[n]);

/**
 * entrée n: int*
 * entrée/sortie tab_bus: tableau de bus de taille n
 * pré-cond: n > 0
 * post-cond: Modifie tab_bus en fonction des filtres appliqués, ainsi que n
 * auteur principal: Flora JIN
 */
void filtre(int* n, Bus tab_bus[]);

/**
 * entrée n: int, tab_bus: tableau de bus de taille n
 * sortie tab_bus.cout_trajet: int
 * pré-cond: n > 0
 * post-cond: tab_bus.cout_trajet contient le cout du trajet c'est a dire 100€ + (50€ par heure)
 * auteur principal: Nicolas OYEZ
 */
void calcul_cout_trajet(int n, Bus tab_bus[n]);

/**
 * entrée n: int, tab_bus: tableau de bus de taille n
 * sortie tab_bus.total_billet: double
 * pré-cond: n > 0
 * post-cond: tab_bus.total_billet contient la somme des billets paye par les passagers
 * auteur principal: Nicolas OYEZ
 */
//void calcul_somme_billet(int n, Bus tab_bus[n]);

/**
 * entrée n: int, tab_bus: tableau de bus de taille n
 * sortie: tab_bus.ca: doouble
 * pré-cond: n > 0
 * post-cond: tab_bus.ca contient le chiffre d'affaire du bus
 * auteur principal: Nicolas OYEZ
 */
void calcul_ca(int n, Bus tab_bus[n]);

/**
 * entrée n: int
 * entrée/sortie tab_bus: tableau de bus de taille n
 * pré-cond: n > 0
 * post-cond: le tableau de bus contient les bus trie par leur ca
 * auteur principal: Nicolas OYEZ
 */
void trie_ca(int n, Bus tab_bus[n]);

/**
 * entrée n: int, tab_bus: tableau de bus de taille n
 * pré-cond: n > 0
 * post-cond: affiche les bus trie par leur ca
 * auteur principal: Nicolas OYEZ
 */
void affichage_trie_ca_trajet(int n, Bus tab_bus[n]);


/**
 * entrée/sortie bus_la_variable: Bus
 * pré-cond: bus_la_variabble.nb_passagers > 0
 * post-cond: les passagers sont triés par prix de billet du plus cher au moins cher
 * auteur principal: Nicolas OYEZ
 */
void trie_passager_prix(Bus bus_la_variable);

/**
 * entrée bus_la_variable: Bus, n: int, tab_bus: tableau de bus de taille n
 * entrée/sortie: nb_meme_trajet: int*, tab_meme_trajet: tableau de bus
 * pré-cond: n > 0
 * post-cond: nb_meme_trajet contient le nombre de bus ayant le meme trajet que bus_la_variable
              tab_meme_trajet contient les bus ayant le meme trajet que bus_la_variable et sont tries par
              date et horaire de depart
 * auteur principal: Nicolas OYEZ
 */
void meme_trajet_trie(Bus bus_la_variable, int n, Bus tab_bus[n], int *nb_meme_trajet, Bus tab_meme_trajet[]);

/**
 * entrée tab_bus: tableau de bus
 * entrée/sortie: n: int*
 * pré-cond
 * post-cond: le nombre n bus peut etre modifie, les pasagers dans des bus avec un ca negatif ont été redirigé
              vers les bus de meme trajet avec la date la plus proche de l'ancien bus
 * auteur principal: Nicolas OYEZ
 */
void rediriger_passager(int *n, Bus tab_bus[]);



#endif // FONCTIONS_H_INCLUDED
