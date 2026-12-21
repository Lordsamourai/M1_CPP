#include <stdlib.h>
#include <stdio.h>
#include <iostream>

#include <SDL.h>
#include <SDL_ttf.h>
#include <unistd.h>

#include "PlatformeCasseBrique.h"

//Commandes de base pour compiler via wsl et sur windows
//Aller sur wsl : wsl
//Aller dans le bon dossier : cd SDL2-2.30.0/TestSDL2
//Compiler le code : g++ jeuCasseBrique.cpp PlatformeCasseBrique.cpp -I../include -I/usr/include/SDL2 -L../build/.libs -lSDL2 -lSDL2_ttf -o main
//Executer le code : LD_LIBRARY_PATH=../build/.libs ./main

int main(int argc, char *argv[])
{
    SDL_Init(SDL_INIT_EVERYTHING);
    SDL_Window *win = SDL_CreateWindow("Fenêtre TP 6 Prog C++", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, ReglageJeu::LARGEUR_FENETRE, ReglageJeu::HAUTEUR_FENETRE, SDL_WINDOW_RESIZABLE);
    
    if(TTF_Init() < 0) {
        std::cout << "Couldn't initialize TTF lib: " << TTF_GetError() << std::endl;
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(win, -1, SDL_RENDERER_PRESENTVSYNC);
    
    PlateformeCasseBrique jeu(renderer);
    while (!jeu.gameOver()) {
        jeu.tick();
    }

    std::string score_text;
    SDL_Color textColor;

    if (jeu.victory()) {
        score_text = "VICTORY | R pour recommencer | Score:  " + std::to_string(jeu.getScore());
        textColor = { 70, 150, 80, 255 };
    } else {
        score_text = "GAME OVER | R pour recommencer | Score: " + std::to_string(jeu.getScore());
        textColor = { 150, 40, 40, 255 };
    }

    auto font = TTF_OpenFont("FreeSans.ttf", 30);

    if(!font) {
        std::cout << "Erreur police : " << TTF_GetError() << std::endl;
        return 1;
    }

    SDL_Surface* textSurface = TTF_RenderText_Solid(font, score_text.c_str(), textColor);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, textSurface);
    SDL_Rect r; 

    SDL_QueryTexture(texture, NULL, NULL, &r.w, &r.h);

    r.x = (ReglageJeu::LARGEUR_FENETRE - r.w) / 2;
    r.y = (ReglageJeu::HAUTEUR_FENETRE - r.h) / 2;

    SDL_RenderCopy(renderer, texture, NULL, &r);
    SDL_RenderPresent(renderer);
    SDL_Delay(5000);
    return EXIT_SUCCESS;
}

