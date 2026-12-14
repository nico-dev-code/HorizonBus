# HorizonBus

Gestion d'une compagnie de bus en C, réalisée en binôme avec Flora Jin
(projet de BUT Informatique, 1re année).

À partir d'un fichier CSV de trajets, le programme permet de rechercher un bus,
trier les trajets, ajouter / modifier / supprimer des passagers, filtrer, calculer
le chiffre d'affaires et supprimer les trajets déficitaires en redirigeant leurs passagers.

Démo en ligne : <lien vers ton portfolio>

## Lancer le programme

    gcc main.c fonctions.c -o horizonbus
    ./horizonbus

Le fichier `trajets_bus.csv` doit être dans le dossier où tu lances le programme.
Sous Linux ou macOS, convertis d'abord ses fins de ligne Windows :

    sed -i 's/\r$//' trajets_bus.csv

## Fichiers

- `main.c` : le menu
- `fonctions.c` / `fonctions.h` : les fonctionnalités
- `types.h` : les structures (Bus, Passager, Date)
- `trajets_bus.csv` : les données (fictives)