#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//afficher Mat2i dans la console
void afficherMatrice(int** matrice, int n) {
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            printf("%d ", matrice[i][j]);
        }
        printf("\n");
    }
}

//allouer mémoire à mat2i
int** allouerMatrice(int n) {
    int** matrice = malloc(sizeof(int*)*n);
    for(int i=0; i<n; i++) {
        matrice[i] = malloc(sizeof(int)*n);
    }
    return matrice;
}

//désallouer mémoire à mat2i
void detruireMatrice(int** matrice, int n) {
    for(int i=0; i<n; i++) {
        free(matrice[i]);
    }
    free(matrice);
}

//donner des coeffs aléatoires entre 0 et 100 à la mat2i "matrice"
void initialiserAleatoirementMatrice(int** matrice, int n) {
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            int randNum = rand() % 101; //nombre aléatoire entre 0 et 100
            matrice[i][j] = randNum;
        }
    }
}

//renvoie mat2i de taille n-1 * n-1 qui est le mineur de la mat2i "matrice"
int** mineur(int** matrice, int n, int indiceCol) {
    //ALLOUER LA MATRICE MINEUR
    int** mineur = malloc(sizeof(int*)*(n-1));
    for(int i=0; i<(n-1); i++) {
        mineur[i] = malloc(sizeof(int)*(n-1));
    }

    //RECUPERER SES COEFFS
    int ligneMineur = 0;
    for (int i = 0; i < n; i++) {
        if (i == 0) { //on retire toujours la ligne 1 avec la colonne j
            continue;
        }
        
        int colMineur = 0;
        for (int j = 0; j < n; j++) {
            if (j == indiceCol) continue;  // Sauter indiceCol
            mineur[ligneMineur][colMineur] = matrice[i][j];
            colMineur++;
        }
        ligneMineur++;
    }

    return mineur;
}

//calcul de déterminant utilisant la formule de Laplace
int determinant(int** matrice, int n) {
    if (n==1) return matrice[0][0]; //si mat de taille 1, retourner scalaire

    int result=0;
    int signe = -1;
    for(int j=0; j<n; j++) {
        //SIGNE = (-1)^(1+j) cf sujet
        if (j%2 == 1) signe = 1;
        else signe = -1;
        //FORMULE RECURSIVE
        int** M = mineur(matrice, n, j);
        result += matrice[0][j]*signe*determinant(M, n-1);
        detruireMatrice(M, n-1); //libérer mémoire
    }
    return result;
}

int main() {
    int deb, fin, det, calcTime;

    for(int i=3; i<14; i++) {
        int** M = allouerMatrice(i);
        initialiserAleatoirementMatrice(M, i);

        //CALCUL DET + MESURE TPS
        deb = clock();
        det = determinant(M, i);
        detruireMatrice(M, i);
        fin = clock();

        calcTime = (fin-deb)/CLOCKS_PER_SEC;

        printf("det(M_%02d) = %10d, temps de calcul %d s\n", i, det, (int)calcTime);
    }
}