#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "affichage.h"
#include "define.h"

const char* nom_verrou = ".verrouData";

/* Si fichier libre, on le verrouille pour le modifier */

void createlock(){
    FILE* fichier = NULL;
    fichier = fopen(nom_verrou, "w");
    fclose(fichier);
}

/* Une fois écriture terminée, on dévérouille le fichier */

void removelock(){
    remove(nom_verrou) ;
}

/* Vérification si verrou déjà en place */

int test_verrou()
{
    if( access( nom_verrou, F_OK ) != -1 )
    { 
        printf("Fichier verrou existe");
        return 0 ;
    }
    return 1 ;
}

/* Fonction d'affichage, vérifie les données et écrit ds le fichier si pas de verrou */

void affichage(oxy myOxy){

    oxy temp;

    if( test_verrou() == 0 )
    { 
        printf("Fichier Data.txt verrouillé");
        return ;
    }

    createlock();

    //On ouvre le fichier en w+ afin de remplacer les données pré-existantes
    char* new_file = "Data.txt" ;
    FILE* fichier ; 
    fichier = fopen(new_file,"w+");

    /* on regarde si le fichier est bien ouvert */
    if (fichier == NULL)  
    {
        printf("Impossible d'ouvrir le fichier");
        return ;
    }
    // On écrit dans le fichier si valeurs correctes 
    
    fprintf(fichier,"%d\n", myOxy.spo2);
    fprintf(fichier,"%d\n" ,myOxy.pouls);
        
    fclose(fichier);
    removelock();


}

