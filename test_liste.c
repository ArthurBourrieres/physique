#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>

int main(){

    typedef struct Balles Balles;
    struc Balles{
        Vec2 curent_pos;
        Vec2 old_pos;
        Vec2 acceleration;

    }

    typedef struct Element Element;
    struct Element{
        int nombre;
        Element *suivant;
    };

    typedef struct Liste Liste;
    struct Liste{
        Element *premier
    };

    Liste *initialisation(){
        Liste *liste = malloc(sizeof(*liste));
        Element *element = malloc(sizeof(*element));
        
        if (liste == NULL || element == NULL){
            exit(EXIT_FAILURE);
        }

        element->nombre = 0;
        element->suivant = NULL;
        liste->premier = element;

        return liste;
    }

    void insertion(Liste *liste, int nvNombre){
        Element *nouveau = malloc(sizeof(*nouveau));
        if (liste == NULL || nouveau == NULL){
            exit(EXIT_FAILURE);
        }
        nouveau->nombre = nvNombre;

        nouveau->suivant = liste->premier;
        liste->premier = nouveau;
    }

    void suppresion(Liste *liste){
        if (liste ==NULL){
            exit(EXIT_FAILURE);
        }
        if (liste->premier != NULL){
            Element *aSupprimer = liste->premier;
            liste->premier = liste->premier->suivant;
            free(aSupprimer);
        }
    
    }

    void afficherListe(Liste *liste){
        if (liste == NULL){
        exit(EXIT_FAILURE);
        }

        Element *actuel = liste->premier;

        while (actuel != NULL){
            printf("%d -> ", actuel->nombre);
            actuel = actuel->suivant;
            }

        printf("NULL\n");
    }

    Liste *maliste = initialisation();

    for(int i = 0; i <= 5; i++){
        insertion(maliste, i);
        afficherListe(maliste);
    }
    
    suppresion(maliste);
    afficherListe(maliste);
}