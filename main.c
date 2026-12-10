#include "raylib.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

//gcc main.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o physique

const Vector2 g = {0.0f , 400.0f};
const float radius = 10.f;
const int screenWidth = 800;
const int screenHeight = 450;
const float restitution = 0.7f;


typedef struct Balles Balles;
struct Balles{
        Vector2 curent_pos;
        Vector2 old_pos;
        Vector2 acceleration;

    };

typedef struct Element Element;
    struct Element{
        Balles ball;
        Element *suivant;
    };

typedef struct Liste Liste;
    struct Liste{
        Element *premier;
    };


Liste *initialisation(){
        Liste *liste = malloc(sizeof(*liste));
        Element *element = malloc(sizeof(*element));
        
        if (liste == NULL || element == NULL){
            exit(EXIT_FAILURE);
        }

        element->ball = (Balles){
        .curent_pos = {400.f, 400.f},
        .old_pos = {390.f, 400.f},
        .acceleration = {0.0f, 100.0f}};

        element->suivant = NULL;
        liste->premier = element;

        return liste;
    }    

void insertion(Liste *liste, Balles nvBall){
        Element *nouveau = malloc(sizeof(*nouveau));
        if (liste == NULL || nouveau == NULL){
            exit(EXIT_FAILURE);
        }
        nouveau->ball = nvBall;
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
            printf("(%.1f, %.1f) -> ", actuel->ball);
            actuel = actuel->suivant;
            }

        printf("NULL\n");
    }

void gravity(Balles *b){
    b->acceleration.x += g.x;
    b->acceleration.y += g.y;
}

void plot(Liste *ballListe){
    Element *actuel = ballListe->premier;
    while (actuel != NULL) {
        DrawCircleV(actuel->ball.curent_pos, radius, RED); 
        actuel = actuel->suivant;                      
        }
}

void update_position(Balles *ball, float dt) {
    Vector2 velocity = {
        ball->curent_pos.x - ball->old_pos.x,
        ball->curent_pos.y - ball->old_pos.y
    };

    ball->old_pos = ball->curent_pos;

    ball->curent_pos.x += velocity.x + ball->acceleration.x * dt * dt;
    ball->curent_pos.y += velocity.y + ball->acceleration.y * dt * dt;

}

void acceleration(Balles *ball, Vector2 acc){
    ball->acceleration.x += acc.x;
    ball->acceleration.y += acc.y;
}

void solver(Balles *ball, float dt){
    
    rebond(ball);
}

void boucle_solver(Liste *L_balles, float dt, int sub_steps){

    float sub_dt = dt / (float)sub_steps;
    Element *actuel = L_balles->premier;
    while(actuel != NULL){
        
        update_position(&actuel->ball, sub_dt);
        gravity(&actuel->ball);
        for (int step = 0; step < sub_steps; step++){
            solver(&actuel->ball, sub_dt);
        }
         actuel = actuel->suivant;
    }
}

void rebond(Balles *ball){

    if (ball->curent_pos.y + radius > (float)screenHeight){
        float velocity = (ball->curent_pos.y - ball->old_pos.y);
        ball->curent_pos.y = (float)screenHeight -radius;
        ball->old_pos.y = ball->curent_pos.y + velocity * restitution;
    }

    if (ball->curent_pos.x + radius > (float)screenWidth){
        float velocity = (ball->curent_pos.x - ball->old_pos.x);
        ball->curent_pos.x = (float)screenWidth -radius;
        ball->old_pos.x = ball->curent_pos.x + velocity * restitution;
        printf("%f %f \n", ball->curent_pos.x, ball->old_pos.x);
    }

    if (ball->curent_pos.x - radius < 0){
        float velocity = (ball->curent_pos.x - ball->old_pos.x);
        ball->curent_pos.x = 0. + radius;
        ball->old_pos.x = ball->curent_pos.x + velocity * restitution;
        printf("%f %f \n", ball->curent_pos.x, ball->old_pos.x);
    }



}



int main(void) {

    Vector2 ballPos = {screenWidth/2, screenHeight/2};
    float speed = 5.0f;

    InitWindow(screenWidth, screenHeight, "raylib - test window");
    SetTargetFPS(60);

    Balles ballTest = {
        .curent_pos = {440.f, 400.f},
        .old_pos = {400.f, 400.f},
        .acceleration = {0.0f, 0.0f}
    };

    Liste *ballListe = initialisation();
    insertion(ballListe, ballTest);
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f){
            dt = 0.05f;
        }
        boucle_solver(ballListe, dt, 8);

        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawCircleV((Vector2){0.f, 0.f}, 100, GREEN);
            plot(ballListe);            


        EndDrawing();
    }

    CloseWindow();
    return 0;
}