#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NB_PIQUETS 3

//Le jeu de Hanoi se fait sur une mat2i taille 3*nbPiquets

//mem allocation pour les piquets
int** allouerPiquets(int nbPalets) {
    int** Piquets = malloc(sizeof(int*)*NB_PIQUETS);
    for(int i=0; i<NB_PIQUETS; i++) {
        Piquets[i] = malloc(sizeof(int)*nbPalets);
        //REMPLIR DE 0
        for(int j=0; j<nbPalets; j++) {
            Piquets[i][j] = 0;
        }
    }

    return Piquets;
}

//renvoie nb de palets/piquet càd nb colonnes!=0 pour la LIGNE indicePiquet.
int nbPaletsParPiquet(int** tours, int nbPalets, int indicePiquet) {
    int H = 0; //cf sujet
    for(int j=0; j<nbPalets; j++) {
        if (tours[indicePiquet][j] != 0) H++;
    }
    return H;
}

//pose les nbPalets sur le premier piquet.
void initialiserPiquets(int** tours, int nbPalets) {
    for(int i = 0; i < nbPalets; i++) {
        tours[0][i] = nbPalets-i;
    }
}
//desallouer la mémoire des piquets
void detruirePiquets(int** Piquets, int nbPalets) {
    for(int i=0; i<NB_PIQUETS; i++) {
        free(Piquets[i]);
    }
    free(Piquets);
}

//afficher les piquets dans la console 
void afficherJeu(int** tours, int nbPalets) {
    printf("\nH:||\n");
    for(int i=0; i<NB_PIQUETS; i++) {
        //au début de chaque ligne: afficher nombrePaletsParPiquet:
        int nbPalParPiq = nbPaletsParPiquet(tours, nbPalets, i);
        printf("%d ||", nbPalParPiq);
        
        //Afficher vals:
        for(int j=0; j<nbPalets; j++) {
            printf("%d ", tours[i][j]);
        }
        printf("\n");
    }
}

//fct qui déplace un palet du la ligne piquetDepart à la ligne piquetArrivee
//Si le move est illegal renvoie -1, sinon renvoie 0.
int deplacerPalet(int** tours, int nbPalets, int piquetDepart, int piquetArrivee) {
    int nbPDepart = nbPaletsParPiquet(tours, nbPalets, piquetDepart);
    int nbPArrivee = nbPaletsParPiquet(tours, nbPalets, piquetArrivee);

    if (!nbPDepart || nbPArrivee>=nbPalets) return -1; //Si pas de palet à bouger / tour arrivee pleine, pb.
    if (nbPArrivee != 0 && tours[piquetDepart][nbPDepart-1] <= tours[piquetArrivee][nbPArrivee-1]) return -1; //Si rayonArrivee < rayonDepart, pb.

    //faire l'échange.
    int temp = tours[piquetDepart][nbPDepart-1];
    tours[piquetDepart][nbPDepart-1]=0;
    tours[piquetArrivee][nbPArrivee]=temp;

    return 0;
}


//fct de resolution cf. pseudo code Wikipedia
//deplace les disques de src vers dest dans l'ordre avec aux comme emplacement temporaire
//affichage est un booléen qui dit si oui on non on doit afficher le jeu à chaque étape
//renvoie le nb de déplacements qu'on a fait
int resoudreHanoi(int** tours, int nbPalets, int src, int aux, int dest, int affichage) {
    int nbSwaps = (1 << nbPalets) - 1; //on doit faire 2^n - 1 swap
    //Si 2k nb de palets, swap(dest, aux).
    if (nbPalets % 2 == 0) {
        int temp = dest;
        dest = aux;
        aux = temp;
    }

    int isMoveLegal=0;
    for (int i = 1; i <= nbSwaps; i++) {
        if (i % 3 == 1) {
            isMoveLegal=deplacerPalet(tours, nbPalets, src, dest);
        } else if (i % 3 == 2) {
            isMoveLegal=deplacerPalet(tours, nbPalets, src, aux);
        } else if (i % 3 == 0) {
            isMoveLegal=deplacerPalet(tours, nbPalets, aux, dest);
        }
        if (!isMoveLegal && affichage) {
            afficherJeu(tours, nbPalets); //Si le move est legal (retour=0) alors afficher
        }
    }
    return nbSwaps;
}


int main() {

    for(int i=4; i<50; i++) {
    //INIT DES PIQUETS
    int** piquets = allouerPiquets(i);
    initialiserPiquets(piquets, i);
    //CALCULCS & MESURE
    int deb = clock();
    int nbDeplacements =resoudreHanoi(piquets, i, 0, 1, 2, 0);
    int fin = clock();
    detruirePiquets(piquets, i);
    
    int tpsCalcul = (fin-deb)/CLOCKS_PER_SEC;
    //AFFICHAGE RESULTAT
    printf("nb palets: %d | nb deplacements: %d |temps resolution: %ds\n\n", i, nbDeplacements, tpsCalcul);
    }
}
