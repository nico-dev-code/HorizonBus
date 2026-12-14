#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "fonctions.h"

void remplir_tab_bus(FILE* f,int n,Bus tab_bus[n]){
    rewind(f);
    for (int i = 0; i<n;i++)
        tab_bus[i] = remplir_bus(f, tab_bus[i]);
}

Bus remplir_bus(FILE* f, Bus bus_la_variable){
    fscanf(f,"%d,",&bus_la_variable.numBus);
    char carac;
    int i = 0;
    carac = fgetc(f);
    while(carac != ',' && carac != EOF){

        bus_la_variable.villeDepart[i] = carac;
        carac = fgetc(f);
        i++;
    }
    carac = fgetc(f);
    bus_la_variable.villeDepart[i] = '\0';
    i = 0;
    while(carac != ',' && carac != EOF){

        bus_la_variable.villeArrive[i] = carac;
        carac = fgetc(f);
        i++;
    }

    bus_la_variable.villeArrive[i] = '\0';

    fscanf(f,"%d/%d/%d",&bus_la_variable.dateDepart.jour,&bus_la_variable.dateDepart.mois,
           &bus_la_variable.dateDepart.annee);
    fscanf(f,",%d",&bus_la_variable.horaireDepart);
    fscanf(f,",%d",&bus_la_variable.horaireArrive);
    bus_la_variable = remplir_passager_in_bus(f, bus_la_variable);

    return bus_la_variable;
}

Bus remplir_passager_in_bus(FILE* f, Bus bus_la_variable){
    char carac = fgetc(f);
    int i = 0, j = 0;
    while (carac !='\n' && carac != EOF){
        fscanf(f, "%d",&bus_la_variable.passagers[i].id);
        while(carac != ':')
            carac = fgetc(f);
        carac = fgetc(f);
        while(carac != ' ' && carac != ':'){

            bus_la_variable.passagers[i].nom[0][j] = carac;
            carac = fgetc(f);
            j++;
        }

        if (carac == ' ')
            carac = fgetc(f);
        bus_la_variable.passagers[i].nom[0][j] = '\0';
        j = 0;
        while(carac != ':'){
            bus_la_variable.passagers[i].nom[1][j] = carac;
            carac = fgetc(f);
            j++;
        }

        bus_la_variable.passagers[i].nom[1][j] = '\0';
        j = 0;
        carac = fgetc(f);
        if (carac != '\n'){
            ungetc(carac,f);
            fscanf(f, "%lf",&bus_la_variable.passagers[i].prixBillet);
            carac = fgetc(f);
        }
        i++;
    }
    bus_la_variable.nb_passagers = i;
    return bus_la_variable;
}

//////////////////////////////////////////////QUESTION 1////////////////////////////////////////////////////////

void affichage_trajets(int n, Bus tab_bus[n]){
    char info[][30] = {"Ville depart: ", "Ville d'arrivee: ", "Date de depart: ",
                "Horaire de depart: ", "Horaire d'arrivee: "};
    printf("Les trajets prevus: \n\n");
    for (int i = 0; i<n; i++){
        printf("%s %s\n", info[0], tab_bus[i].villeDepart);
        printf("%s %s\n", info[1], tab_bus[i].villeArrive);
        printf("%s %02d/%02d/%d\n", info[2], tab_bus[i].dateDepart.jour, tab_bus[i].dateDepart.mois, tab_bus[i].dateDepart.annee);
        printf("%s %04d\n", info[3], tab_bus[i].horaireDepart);
        printf("%s %04d\n", info[4], tab_bus[i].horaireArrive);
        printf("\n");
    }
}

///////////////////////////////////////////////QUESTION 2///////////////////////////////////////////////////////
int chercher_bus(int n, Bus tab_bus[n]){
    int verif = 0, i, id_chercher;
    while(verif == 0){
        printf("Entrer un numeros de bus: ");
        if(scanf("%d", &id_chercher)){
            verif = 1;
        }
        else{
            printf("\nLe numeros de bus rentre est INCORRECT\n");
            fgetc(stdin);
        }
        printf("\n");
    }
    i = 0;
    while(i < n){
        if(id_chercher == tab_bus[i].numBus)
            return i;
        else{
            i++;
        }
    }

    return -1;

}

void affiche_traj_numbus(int n, Bus tab_bus[n]){
    char info[][30] = {"ville depart: ", "ville d'arrivee: ", "Date de depart: ",
                "Horaire de depart: ", "Horaire d'arrivee: "};
    int nb_bus;
    nb_bus = chercher_bus(n, tab_bus);
    if(nb_bus != -1){
        printf("%d\n",tab_bus[nb_bus].numBus);
        printf("%s %s\n", info[0], tab_bus[nb_bus].villeDepart);
        printf("%s %s\n", info[1], tab_bus[nb_bus].villeArrive);
        printf("%s %d/%d/%d\n", info[2], tab_bus[nb_bus].dateDepart.jour, tab_bus[nb_bus].dateDepart.mois, tab_bus[nb_bus].dateDepart.annee);
        printf("%s %04d\n", info[3], tab_bus[nb_bus].horaireDepart);
        printf("%s %04d\n", info[4], tab_bus[nb_bus].horaireArrive);

        printf("\nLes informations des passagers: \n\n");
        printf("--------------\n\n");
        for(int k=0; k < tab_bus[nb_bus].nb_passagers; k++){
            printf("Id passager: %d\n", tab_bus[nb_bus].passagers[k].id);
            printf("Prenom: %s\n", tab_bus[nb_bus].passagers[k].nom[0]);
            printf("Nom: %s\n", tab_bus[nb_bus].passagers[k].nom[1]);
            printf("Prix du billet: %.2lf\n\n", tab_bus[nb_bus].passagers[k].prixBillet);
            printf("--------------\n\n");
        }
    }
    else{
        printf("Le numeros de bus rentre est INCORRECT\n");
        affiche_traj_numbus(n, tab_bus);
    }

    printf("\n");
}
///////////////////////////////////QUESTION 3/////////////////////////////////////////

void tri_insertion_villeDepart_dateDepart(int n, Bus tab_bus[n]){
    char a_comparer[30];
    Date a_comparer_date;
    Bus temp;
    for (int k=1; k<n;k++){
        int j = k;
        strcpy(a_comparer, tab_bus[j].villeDepart);
        a_comparer_date = tab_bus[j].dateDepart;
        temp = tab_bus[j];
        while (j>0 && (strcmp(tab_bus[j-1].villeDepart,a_comparer) > 0)){
            tab_bus[j] = tab_bus[j-1];
            j--;
        }
        while (j>0 && (strcmp(tab_bus[j-1].villeDepart,a_comparer) == 0) && (date_cmp(tab_bus[j-1].dateDepart,a_comparer_date) > 0)){
            tab_bus[j] = tab_bus[j-1];
            j--;
        }
        tab_bus[j] = temp;
    }
}

void affichage_trie_trajet(int n, Bus tab_bus[n]){
    char info[][30] = {"ville depart: ", "ville d'arrivee: ", "Date de depart: ",
                "Horaire de depart: ", "Horaire d'arrivee: "};
    tri_insertion_villeDepart_dateDepart(n, tab_bus);
    printf("Les trajets prevus trié: \n\n");
    for (int i = 0; i<n; i++){
        printf("%s %s\n", info[0], tab_bus[i].villeDepart);
        printf("%s %s\n", info[1], tab_bus[i].villeArrive);
        printf("%s %02d/%02d/%d\n", info[2], tab_bus[i].dateDepart.jour, tab_bus[i].dateDepart.mois, tab_bus[i].dateDepart.annee);
        printf("%s %04d\n", info[3], tab_bus[i].horaireDepart);
        printf("%s %04d\n", info[4], tab_bus[i].horaireArrive);
        printf("\n");
    }
}


int date_cmp(Date x, Date y){
    return (x.annee - y.annee)*365 + (x.mois - y.mois)*30 +(x.jour - y.jour);
}

///////////////////////////////QUESTIONS 4 ET 5//////////////////////////////////////
void add_client(int n, Bus tab_bus[n]){
    int nb_bus;
    nb_bus = chercher_bus(n, tab_bus);
    if(nb_bus != -1){
        int choix = -1;
        while(choix != 0){
            int nb_capa = tab_bus[nb_bus].nb_passagers, verif;
            if(nb_capa < 55){
                printf("Rentrer les informations suivantes:\n\n");
                printf("--------------\n\n");

                verif = 0;
                while(verif==0){
                    printf("Nom: ");
                    scanf("%s", tab_bus[nb_bus].passagers[nb_capa].nom[0]);
                    enlever_retour_chariot(tab_bus[nb_bus].passagers[nb_capa].nom[0]);
                    if(verif_chaine(tab_bus[nb_bus].passagers[nb_capa].nom[0]) == 1){
                        verif = 1;
                    }
                    else
                        printf("\nRentrer un NOM correct!\n\n");
                }


                verif =0;
                while(verif==0){
                    printf("\nPrenom: ");
                    scanf("%s", tab_bus[nb_bus].passagers[nb_capa].nom[1]);
                    enlever_retour_chariot(tab_bus[nb_bus].passagers[nb_capa].nom[1]);
                    if(verif_chaine(tab_bus[nb_bus].passagers[nb_capa].nom[1]) == 1){
                        verif = 1;
                    }
                    else
                        printf("\nRentrer un PRENOM correct!\n");
                }


                verif=0;
                while(verif==0){
                    printf("\nPrix du billet: ");
                    if(scanf("%lf",&tab_bus[nb_bus].passagers[nb_capa].prixBillet)){
                        verif = 1;
                    }
                    else{
                        printf("\nRentrer un PRIX correct\n");
                        fgetc(stdin);
                    }

                }
                tab_bus[nb_bus].passagers[nb_capa].id = nb_capa + 1;
                tab_bus[nb_bus].nb_passagers++;

                printf("\n--------------\n\n");
                printf("Client ajouter !\n");
                printf("\n############################################\n\n");

                choix = -1;
                while(choix>3 || choix<0){
                    printf("\nVoulez-vous ajouter un autre client ?\n1. Oui\n2. Dans un autre bus\n0. Quitter cette fonction\nChoisir une option: ");
                    scanf("%d", &choix);
                    switch(choix){
                        case 0: break;
                        case 1: break;
                        case 2: add_client(n, tab_bus);
                                break;
                        default: printf("\nVeuillez rentrer un choix correct");
                                fgetc(stdin);
                    }
                }
            }
            else{
                printf("Le bus %d est deja complet", tab_bus[nb_bus].numBus);
            }
        }
    }
    else{
        printf("Le numeros de bus rentre est INCORRECT\n\n");
        add_client(n, tab_bus);
    }

}


void suppr_client(int n, Bus tab_bus[n]){
    int nb_bus;
    nb_bus = chercher_bus(n, tab_bus);
    if(nb_bus != -1){
        int choix = -1, id_client;
        while(choix != 0){
            printf("--------------\n\n");
            id_client = chercher_client(tab_bus[nb_bus]);

            for(int k=id_client-1; k<tab_bus[nb_bus].nb_passagers; k++){
                tab_bus[nb_bus].passagers[k].id = tab_bus[nb_bus].passagers[k+1].id-1;
                strcpy(tab_bus[nb_bus].passagers[k].nom[0], tab_bus[nb_bus].passagers[k+1].nom[0]);
                strcpy(tab_bus[nb_bus].passagers[k].nom[1], tab_bus[nb_bus].passagers[k+1].nom[1]);
                tab_bus[nb_bus].passagers[k].prixBillet = tab_bus[nb_bus].passagers[k+1].prixBillet;
            }
            tab_bus[nb_bus].nb_passagers--;
            printf("\n--------------\n");
            printf("\nClient supprimer!\n");
            printf("\n############################################\n\n");

            choix = -1;
            while(choix>3 || choix<0){
                printf("\nVoulez-vous supprimer un autre client ?\n1. Oui\n2. Dans un autre bus\n0. Quitter cette fonction\nChoisir une option: ");
                scanf("%d", &choix);
                switch(choix){
                    case 0: break;
                    case 1: break;
                    case 2: suppr_client(n, tab_bus);
                            break;
                    default: printf("\nVeuillez rentrer un choix correct");
                            fgetc(stdin);
                }
            }

        }
    }
    else{
        printf("Le numeros de bus rentre est INCORRECT\n\n");
        suppr_client(n, tab_bus);
    }


}


void modif_info_client(int n, Bus tab_bus[n]){
    int nb_bus;
    nb_bus = chercher_bus(n, tab_bus);

    if(nb_bus != -1){
        int choix=-1 , verif, id_client;
        while(choix != 0){
            id_client = chercher_client(tab_bus[nb_bus])- 1;
            printf("\n--------------\n");

            int choix_modif = -1;
            if(tab_bus[nb_bus].passagers[id_client].nom[0][0] != '\0'){
                choix_modif = 0;
                while(choix_modif>2 || choix_modif<1){
                    printf("\nVoulez vous modifier son prenom (%s):", tab_bus[nb_bus].passagers[id_client].nom[0]);
                    printf("\n1. Oui");
                    printf("\n2. Non");
                    printf("\nChoisir une option: ");
                    scanf("%d", &choix_modif);
                    switch(choix_modif){
                        case 1: verif = 0;
                                while(verif == 0){
                                    printf("\nNouveau prenom: ");
                                    scanf("%s", tab_bus[nb_bus].passagers[id_client].nom[0]);
                                    enlever_retour_chariot(tab_bus[nb_bus].passagers[id_client].nom[0]);
                                    if(verif_chaine(tab_bus[nb_bus].passagers[id_client].nom[0]) == 1)
                                        verif = 1;
                                    else{
                                        printf("\nRentrer un PRENOM correct!");
                                    }
                                }
                                break;
                        case 2: break;
                        default: printf("\nVeuillez rentrer un choix correct\n");
                                fgetc(stdin);
                    }
                }
            }
            else{
                verif = 0;
                while(verif == 0){
                    printf("\nCe client n'a pas de prenom\n");
                    printf("Rentrer un prenom: ");
                    scanf("%s", tab_bus[nb_bus].passagers[id_client].nom[0]);
                    enlever_retour_chariot(tab_bus[nb_bus].passagers[id_client].nom[0]);
                    if(verif_chaine(tab_bus[nb_bus].passagers[id_client].nom[0]) == 1)
                        verif = 1;
                    else{
                        printf("\nRentrer un PRENOM correct!\n");
                    }
                }
            }
            printf("\n--------------\n");
            if(tab_bus[nb_bus].passagers[id_client].nom[1][0] != '\0'){
                choix = 0;
                while(choix>2 || choix<1){
                    printf("\nVoulez vous modifier son nom (%s):", tab_bus[nb_bus].passagers[id_client].nom[1]);
                    printf("\n1. Oui");
                    printf("\n2. Non");
                    printf("\nChoisir une option: ");
                    scanf("%d", &choix);
                    switch(choix){
                        case 1: verif = 0;
                                while(verif == 0){
                                    printf("\nNouveau nom: ");
                                    scanf("%s", tab_bus[nb_bus].passagers[id_client].nom[1]);
                                    enlever_retour_chariot(tab_bus[nb_bus].passagers[id_client].nom[1]);
                                    if(verif_chaine(tab_bus[nb_bus].passagers[id_client].nom[1]) == 1)
                                        verif = 1;
                                    else{
                                        printf("\nRentrer un NOM correct!");
                                    }
                                }
                                break;
                        case 2: break;
                        default: printf("\nVeuillez rentrer un choix correct\n");
                                fgetc(stdin);
                    }
                }
            }
            else{
                verif = 0;
                while(verif == 0){
                    printf("\nCe client n'a pas de nom\n");
                    printf("Veuillez rentrer un nom: ");
                    scanf("%s", tab_bus[nb_bus].passagers[id_client].nom[1]);
                    enlever_retour_chariot(tab_bus[nb_bus].passagers[id_client].nom[1]);
                    if(verif_chaine(tab_bus[nb_bus].passagers[id_client].nom[id_client]) == 1)
                        verif = 1;
                    else{
                        printf("\nRentrer un NOM correct!\n");
                    }
                }
            }
            printf("\n--------------\n");
            if(tab_bus[nb_bus].passagers[id_client].prixBillet != '\0'){
                choix = 0;
                while(choix>2 || choix<1){
                    printf("\nVoulez vous modifier le prix (%.2lf):", tab_bus[nb_bus].passagers[id_client].prixBillet);
                    printf("\n1. Oui");
                    printf("\n2. Non");
                    printf("\nChoisir une option: ");
                    scanf("%d", &choix);
                    switch(choix){
                        case 1: verif = 0;
                                while(verif == 0){
                                    printf("\nNouveau prix: ");
                                    if(scanf("%lf", &tab_bus[nb_bus].passagers[id_client].prixBillet))
                                        verif = 1;
                                    else{
                                        printf("\nRentrer un PRIX correct!");
                                        fgetc(stdin);
                                    }
                                }
                                break;
                        case 2: break;
                        default: printf("\nVeuillez rentrer un choix correct\n");
                                fgetc(stdin);
                    }
                }
            }
            else{
                verif = 0;
                while(verif == 0){
                    printf("\nCe client n'a pas le prix de son billet\n");
                    printf("Veuillez rentrer un prix: ");
                    if(scanf("%lf", &tab_bus[nb_bus].passagers[id_client].prixBillet))
                        verif = 1;
                    else{
                        printf("\nRentrer un PRIX correct!\n");
                        fgetc(stdin);
                    }
                }
            }
            printf("\n--------------\n");
            printf("\nInformation du client %d modifie!\n", tab_bus[nb_bus].passagers[id_client].id);
            printf("\n############################################\n\n");
            choix = -1;
            while(choix>3 || choix<0){
                printf("\nVoulez-vous modifier un autre client ?\n1. Oui\n2. Dans un autre bus\n0. Quitter cette fonction\nChoisir une option: ");
                scanf("%d", &choix);
                switch(choix){
                    case 0: break;
                    case 1: break;
                    case 2: modif_info_client(n, tab_bus);
                            break;
                    default: printf("\nVeuillez rentrer un choix correct\n");
                            fgetc(stdin);
                }
            }
        }
    }
    else{
        printf("Le numeros de bus rentre est INCORRECT\n\n");
        modif_info_client(n, tab_bus);
    }
}

int chercher_client(Bus bus_la_variable){
    int verif = 0, id_client;
    while(verif == 0){
        printf("Rentrer un id entre 1 et %d: \n\n", bus_la_variable.nb_passagers);
        if(scanf("%d", &id_client) && (id_client>0 && id_client<=bus_la_variable.nb_passagers)){
            return id_client;
        }
        else{
            printf("\nL'id client rentre est INCORRECT\n\n");
            fgetc(stdin);
        }
    }
    return 0;
}

void enlever_retour_chariot(char chaine[]){
    int i =0;
    while(chaine[i] != '\n'){
        i++;
    }
    chaine[i] = '\0';
}

int verif_chaine(char chaine[]){
    int i=0;
    int verif = 1;
    if(chaine[i] == '\0'){
        verif=0;
    }

    while(chaine[i] != '\0' &&  verif == 1){
        if( !((chaine[i] >= 'A' && chaine[i] <= 'Z') || (chaine[i] >= 'a' && chaine[i] <= 'z'))){
            verif = 0;
        }
        i++;
    }

    return verif;
}
//////////////////////////////////QUESTION 6///////////////////////////////////////////
void sauvegarder(int n, Bus tab_bus[n]){
    FILE* f = fopen(chemin_s, "w");
    if ( f == NULL){
        perror("Echec creation fichier\n");
        exit(EXIT_FAILURE);
    }
    for (int i=0; i<n; i++){
        fprintf(f,"%d,%s,%s,%02d/%02d/%d",tab_bus[i].numBus, tab_bus[i].villeDepart,tab_bus[i].villeArrive, tab_bus[i].dateDepart.jour,tab_bus[i].dateDepart.mois,tab_bus[i].dateDepart.annee);
        if (tab_bus[i].horaireDepart != 0)
            fprintf(f,",%04d",tab_bus[i].horaireDepart);
        else
            fputc(',',f);
        if (tab_bus[i].horaireArrive != 0)
            fprintf(f,",%04d",tab_bus[i].horaireArrive);
        else
            fputc(',',f);
        for (int j = 0; j<tab_bus[i].nb_passagers; j++){
            fprintf(f,",%d:%s %s:",tab_bus[i].passagers[j].id, tab_bus[i].passagers[j].nom[0], tab_bus[i].passagers[j].nom[1]);
            if (tab_bus[i].passagers[j].prixBillet != 0)
                fprintf(f,"%.2lf", tab_bus[i].passagers[j].prixBillet);
        }
        fputc('\n',f);
    }
    fclose(f);
}
////////////////////////////////////QUESTION 7 ET 8///////////////////////////////////////////
void filtre(int* n, Bus tab_bus[]){
    int option = 0;
    int verif[4] = {0,0,0,0};
    char villeD_filtre[TAILLE];
    char villeA_filtre[TAILLE];
    Date date_filtre;
    printf("Quel filtre voulez-vous appliquer?\n");
    while(option != 1 && option != 2){
        printf("Un filtre sur la ville de depart?\n");
        printf("1. Oui\n");
        printf("2. Non\n");
        printf("Choisir une option: ");
        scanf("%d", &option);
        switch(option){
            case 1: while(verif[0] == 0){
                        printf("Ville de depart: ");
                        scanf("%s", villeD_filtre);
                        enlever_retour_chariot(villeD_filtre);
                        if(verif_chaine(villeD_filtre) == 1){
                            if (villeD_filtre[0] > 'Z')
                                villeD_filtre[0] = villeD_filtre[0] - 32;
                            verif[0] = 1;
                        }
                        else
                            printf("Rentrer une VILLE correcte!\n");
                    }
                    break;
            case 2: break;
            default: printf("Veuillez rentrer un choix correct\n");
                    fgetc(stdin);
        }
    }
    option = 0;
    while(option != 1 && option != 2){
        printf("Un filtre sur la ville d'arrivee?\n");
        printf("1. Oui\n");
        printf("2. Non\n");
        printf("Choisir une option: ");
        scanf("%d", &option);
        switch(option){
            case 1: while(verif[1] == 0){
                        printf("Ville d'arrivee: ");
                        scanf("%s", villeA_filtre);
                        enlever_retour_chariot(villeA_filtre);
                        if(verif_chaine(villeA_filtre) == 1){
                            if (villeA_filtre[0] > 'Z')
                                villeA_filtre[0] = villeA_filtre[0] - 32;
                            verif[1] = 1;
                        }
                        else
                            printf("Rentrer une VILLE correcte!\n");
                    }
                    break;
            case 2: break;
            default: printf("Veuillez rentrer un choix correct\n");
                    fgetc(stdin);
        }
    }
    option = 0;
    while(option != 1 && option != 2){
        printf("Un filtre sur la date de depart?\n");
        printf("1. Oui\n");
        printf("2. Non\n");
        printf("Choisir une option: ");
        scanf("%d", &option);
        switch(option){
            case 1: while(verif[2] == 0){
                        printf("Date en format DD/MM/YYYY: ");
                        if(scanf("%d/%d/%d", &date_filtre.jour, &date_filtre.mois, &date_filtre.annee)){
                            verif[2] = 1;
                        }
                        else {
                            printf("Rentrer une DATE correcte!\n");
                            fgetc(stdin);
                        }
                    }
                    break;
            case 2: break;
            default: printf("Veuillez rentrer un choix correct\n");
                        fgetc(stdin);
        }
    }
    option = 0;
    while(option != 1 && option != 2){
        printf("Un filtre pour garder uniquement les trajets arrivant le lendemain?\n");
        printf("1. Oui\n");
        printf("2. Non\n");
        printf("Choisir une option: ");
        scanf("%d", &option);
        switch(option){
            case 1: verif[3] = 1;
                    break;
            case 2: break;
            default: printf("Veuillez rentrer un choix correct\n");
                    fgetc(stdin);
        }
    }
    *n = 0;
    for (int i = 0; i<NB_BUS; i++){
        option = 1;
        if (verif[0] == 1){
            if (strcmp(tab_bus[i].villeDepart, villeD_filtre) != 0 )
                option = 0;
        }
        if (verif[1] == 1){
            if (strcmp(tab_bus[i].villeArrive, villeA_filtre) != 0 )
                option = 0;
        }
        if (verif[2] == 1){
            if (date_cmp(tab_bus[i].dateDepart, date_filtre) != 0)
                option = 0;
        }
        if (verif[3] == 1){
            if (tab_bus[i].horaireDepart <= tab_bus[i].horaireArrive )
                option = 0;
        }
        if (option == 1){
            tab_bus[*n] = tab_bus[i];
            *n = *n +1;
        }
    }
}
/////////////////////////////////////QUESTION 10//////////////////////////////////////////

void calcul_cout_trajet(int n, Bus tab_bus[n]){
    int duree_trajet;
    int heure_depart;
    int heure_arrive;
    for(int i=0; i<n; i++){
        heure_depart = tab_bus[i].horaireDepart/100;
        heure_arrive = tab_bus[i].horaireArrive/100;

        if(heure_arrive >= heure_depart)
            duree_trajet = heure_arrive - heure_depart;
        else
            duree_trajet = (24 - heure_depart) + heure_arrive;
        tab_bus[i].cout_trajet = 100 + 50*duree_trajet;
    }
}


void calcul_somme_billet(int n, Bus tab_bus[n]){
    for(int i = 0; i<n; i++){
        tab_bus[i].total_billet = 0;
        for(int j = 0; j<tab_bus[i].nb_passagers; j++){
            tab_bus[i].total_billet += tab_bus[i].passagers[j].prixBillet;
        }
    }
}


void calcul_ca(int n, Bus tab_bus[n]){
    calcul_cout_trajet(n, tab_bus);
    calcul_somme_billet(n, tab_bus);
    for(int i = 0; i<n; i++){
        tab_bus[i].ca = tab_bus[i].total_billet - (double)tab_bus[i].cout_trajet;
    }

}


void trie_ca(int n, Bus tab_bus[n]){
    int i, j;
    Bus temp;
    calcul_ca(n, tab_bus);
    for(i = 0; i < n-1; i++){
        for(j = 0; j < n-i-1; j++){
            if(tab_bus[j].ca < tab_bus[j+1].ca){
                temp = tab_bus[j];
                tab_bus[j] = tab_bus[j+1];
                tab_bus[j+1] = temp;
            }
        }
    }
}


void affichage_trie_ca_trajet(int n, Bus tab_bus[n]){
    char info[][30] = {"Bus numero: ", "Ville depart: ", "Ville d'arrivee: ", "Date de depart: ",
                "Horaire de depart: ", "Horaire d'arrivee: ", "Chiffre d'affaire: "};
    trie_ca(n, tab_bus);
    printf("Les trajets prevus trie par CA: \n\n");
    for (int i = 0; i<n; i++){
        printf("--------------\n\n");
        printf("%s %d\n", info[0], tab_bus[i].numBus);
        printf("%s %s\n", info[1], tab_bus[i].villeDepart);
        printf("%s %s\n", info[2], tab_bus[i].villeArrive);
        printf("%s %d/%d/%d\n", info[3], tab_bus[i].dateDepart.jour, tab_bus[i].dateDepart.mois, tab_bus[i].dateDepart.annee);
        printf("%s %04d\n", info[4], tab_bus[i].horaireDepart);
        printf("%s %04d\n", info[5], tab_bus[i].horaireArrive);
        printf("%s %.2lf\n\n", info[6], tab_bus[i].ca);
    }
    printf("--------------\n");
}


void trie_passager_prix(Bus bus_la_variable){
    Bus temp;
    int i, j;
    for(i = 1; i<bus_la_variable.nb_passagers; i++){
        temp.passagers[0] = bus_la_variable.passagers[i];
        j = i - 1;
        while(j>=0 && bus_la_variable.passagers[j].prixBillet < temp.passagers[0].prixBillet){
            bus_la_variable.passagers[j + 1] = bus_la_variable.passagers[j];
            j--;
        }
        bus_la_variable.passagers[j + 1] = temp.passagers[0];
    }
    /*
    for(int k = 0; k<bus_la_variable.nb_passagers; k++){
        printf("%d\n", bus_la_variable.passagers[k].id);
        printf("%.2lf\n\n", bus_la_variable.passagers[k].prixBillet);
    }
    */
}


void meme_trajet_trie(Bus bus_la_variable, int n, Bus tab_bus[n], int* nb_meme_trajet, Bus tab_meme_trajet[]){
    for(int i = 0; i < n; i++){
        if(strcmp(bus_la_variable.villeDepart, tab_bus[i].villeDepart) == 0 && strcmp(bus_la_variable.villeArrive, tab_bus[i].villeArrive) == 0 && bus_la_variable.numBus != tab_bus[i].numBus){
            tab_meme_trajet[*nb_meme_trajet] = tab_bus[i];
            (*nb_meme_trajet)++;
        }

    }
    for(int j = 1; j < *nb_meme_trajet; j++){
        Bus temp = tab_meme_trajet[j];
        int k = j - 1;
        while(k >= 0 && (date_cmp(tab_meme_trajet[k].dateDepart,temp.dateDepart) > 0 || (date_cmp(tab_meme_trajet[k].dateDepart,temp.dateDepart) == 0
                         && tab_meme_trajet[k].horaireDepart > temp.horaireDepart) )){

            tab_meme_trajet[k + 1] = tab_meme_trajet[k];
            k--;
        }
        tab_meme_trajet[k + 1] = temp;
    }
}


void rediriger_passager(int *n, Bus tab_bus[]){
    Bus tab_meme_bus[100];
    int nb_meme_trajet, nb_transfere, transfere;
    int i, k, j;
    double gain = 0;
    calcul_ca(*n, tab_bus);
    for(i = 0; i < *n; i++){
        if(tab_bus[i].ca < 0){
            trie_passager_prix(tab_bus[i]);
            meme_trajet_trie(tab_bus[i], *n, tab_bus,&nb_meme_trajet, tab_meme_bus);
            k = 0;
            nb_transfere = 0;
            transfere =1;
            printf("\n\n--------------\n");
            while(k < nb_meme_trajet && transfere != 0){
                for(int l = 0; l < *n && transfere != 0; l++){
                    if(tab_bus[l].numBus == tab_meme_bus[k].numBus && tab_bus[l].nb_passagers < 55 ){
                        printf("\nLes passager du bus %d: ", tab_bus[i].numBus);
                        for(j = nb_transfere; j < tab_bus[i].nb_passagers && tab_bus[l].nb_passagers < 55; j++){
                            printf("%s %s/", tab_bus[i].passagers[j].nom[0], tab_bus[i].passagers[j].nom[1]);
                            int pos = tab_bus[l].nb_passagers;
                            tab_bus[l].passagers[pos] = tab_bus[i].passagers[j];
                            tab_bus[l].passagers[pos].id = pos + 1;
                            tab_bus[l].nb_passagers++;
                            nb_transfere++;
                            if(nb_transfere == tab_bus[i].nb_passagers)
                                transfere = 0;
                        }
                        printf("\nOn ete deplace dans le bus numero: %d\n", tab_bus[l].numBus);
                    }
                }
                k++;
            }
            gain += tab_bus[i].ca;
            for(int m = i; m < *n - 1; m++){
                tab_bus[m] = tab_bus[m + 1];
            }

            (*n)--;
            i--;
        }
    }
    printf("\n\n--------------");
    printf("\n\nLe gain genere par cette operation est de: %.2lf", gain * -1);
}
