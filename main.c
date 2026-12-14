#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "fonctions.h"

int main()
{
    FILE* fic = fopen(chemin, "r+");
    int i = -1;
    int nbrBus = NB_BUS;
    Bus tab_bus[nbrBus];
    if ( fic == NULL){
        perror("Echec creation fichier\n");
        exit(EXIT_FAILURE);
    }
    remplir_tab_bus(fic, NB_BUS, tab_bus);
    while(i != 0){
        printf("Horizon Bus:\n\n");
        printf("1. Affichage de tous les trajets\n");
        printf("2. Rechercher un bus\n");
        printf("3. Affichage de tous les trajets tries\n");
        printf("4. Ajouter un ou des clients\n");
        printf("5. Supprimer un ou des clients\n");
        printf("6. Modifier les informations d'un client\n");
        printf("7. Sauvegarder les donnees dans un nouveau fichier\n");
        printf("8. Placer un filtre sur les trajets\n");
        printf("9. Affichage de tous les trajets tries par CA\n");
        printf("10. Supprime les trains avec un ca negatif et redirige les passagers\n");
        printf("11. Reinitialiser les filtres, les passagers ajouter/supprimer/modifier\n");
        printf("0. Quitter\n\n");
        printf("Choisir une option: ");
        scanf("%d", &i);
        switch(i){
            case 0: printf("\n\n############################################\n\n");
                    printf("\nAu revoir ...\n");
                    printf("\n\n############################################\n\n");
                    break;
            case 1: printf("\n\n############################################\n\n");
                    affichage_trajets(nbrBus, tab_bus);
                    printf("\n\n############################################\n\n");
                    break;
            case 2: printf("\n\n############################################\n\n");
                    affiche_traj_numbus(nbrBus, tab_bus);
                    printf("\n\n############################################\n\n");
                    break;
            case 3: printf("\n\n############################################\n\n");
                    affichage_trie_trajet(nbrBus, tab_bus);
                    printf("\n\n############################################\n\n");
                    break;
            case 4: printf("\n\n############################################\n\n");
                    add_client(nbrBus, tab_bus);
                    printf("\n\n############################################\n\n");
                    break;
            case 5: printf("\n\n############################################\n\n");
                    suppr_client(nbrBus, tab_bus);
                    printf("\n\n############################################\n\n");
                    break;
            case 6: printf("\n\n############################################\n\n");
                    modif_info_client(nbrBus, tab_bus);
                    printf("\n\n############################################\n\n");
                    break;
            case 7: printf("\n\n############################################\n\n");
                    sauvegarder(nbrBus, tab_bus);
                    printf("\n\n############################################\n\n");
                    break;
            case 8: printf("\n\n############################################\n\n");
                    filtre(&nbrBus, tab_bus);
                    printf("\n\n############################################\n\n");
                    break;
            case 9: printf("\n\n############################################\n\n");
                    affichage_trie_ca_trajet(nbrBus, tab_bus);
                    printf("\n\n############################################\n\n");
                    break;
            case 10: printf("\n\n############################################\n\n");
                     rediriger_passager(&nbrBus, tab_bus);
                     printf("\n\n############################################\n\n");
                     break;
            case 11: printf("\n\n############################################\n\n");
                     nbrBus = NB_BUS;
                     remplir_tab_bus(fic, nbrBus, tab_bus);
                     printf("\n\n############################################\n\n");
                     break;
            default: printf("Veuillez rentrer un choix correct\n\n");
                     fgetc(stdin);

        }
    }

    fclose(fic);
    return 0;
}

