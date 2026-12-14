#ifndef TYPES_H_INCLUDED
#define TYPES_H_INCLUDED

#define chemin "trajets_bus.csv"
#define chemin_s "trajets_bus(sauvegarde).csv"
#define TAILLE 30
#define NB_BUS 400

typedef struct{
    int id;
    char nom[2][TAILLE];
    double prixBillet;
} Passager;

typedef struct{
    int jour;
    int mois;
    int annee;
} Date ;

typedef struct{
    int numBus;
    char villeDepart[TAILLE];
    char villeArrive[TAILLE];
    Date dateDepart;
    int horaireDepart;
    int horaireArrive;
    Passager passagers[55];
    int nb_passagers;
    int cout_trajet;
    double total_billet;
    double ca;
} Bus;



#endif // TYPES_H_INCLUDED
