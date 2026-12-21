#include "PlatformeCasseBrique.h"
#include <SDL_ttf.h>
#include <cstdlib>
#include <ctime>
#include <iostream>

PlateformeCasseBrique::PlateformeCasseBrique(SDL_Renderer *renderer) : monRenderer(renderer) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    restart();
}

void PlateformeCasseBrique::initBriques() {
    monVectBriques.clear();
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 12; j++) {
            Brique b;
            b.x = j * (ReglageJeu::LONGUEUR_BRIQUE + ReglageJeu::ESPACE_BRIQUE) + 20;
            b.y = i * (ReglageJeu::EPAISSEUR_BRIQUE + ReglageJeu::ESPACE_BRIQUE) + 20;
            if (std::rand() % 5 == 0) b.solide = 2;
            monVectBriques.push_back(b);
        }
    }
}

void PlateformeCasseBrique::initJoueurBalle() {
    monPlateau.x = (ReglageJeu::LARGEUR_FENETRE - monPlateau.largeur) / 2;
    monPlateau.y = ReglageJeu::HAUTEUR_FENETRE - ReglageJeu::HAUTEUR_FENETRE / 8;
    monPlateau.vitesse = 0;
    Balle b;
    b.x = ReglageJeu::LARGEUR_FENETRE / 2.0;
    b.y = ReglageJeu::HAUTEUR_FENETRE / 2.0;
    b.vDirX = 3.0;
    b.vDirY = -3.0;
    monVectBalles.push_back(b);
}

void PlateformeCasseBrique::miseAjourPosPlateau() {
    monPlateau.x += static_cast<int>(monPlateau.vitesse);

    if (monPlateau.x < 0) 
        monPlateau.x = 0;

    if (monPlateau.x + monPlateau.largeur > ReglageJeu::LARGEUR_FENETRE)
        monPlateau.x = ReglageJeu::LARGEUR_FENETRE - monPlateau.largeur;
}

void PlateformeCasseBrique::miseAjourVectVitesse(Balle &uneBalle) {
    const int rayon = ReglageJeu::LARGEUR_BALLE;
    if (uneBalle.x + rayon >= ReglageJeu::LARGEUR_FENETRE && uneBalle.vDirX > 0)
        uneBalle.vDirX *= -1;

    if (uneBalle.x - rayon <= 0 && uneBalle.vDirX < 0)
        uneBalle.vDirX *= -1;

    if (uneBalle.y - rayon <= 0 && uneBalle.vDirY < 0)
        uneBalle.vDirY *= -1;

    if (monPlateau.collision(uneBalle) && uneBalle.vDirY > 0) {
        uneBalle.vDirY *= -1;
        uneBalle.y = monPlateau.y - rayon;
    }

    for (auto &b : monVectBriques) {
        if (b.solide > 0 && b.collision(uneBalle)) {
            uneBalle.vDirY *= -1;
            if (b.solide == 2) {
                Balle nouvelleBalle = uneBalle;
                nouvelleBalle.vDirX = -uneBalle.vDirX;
                monVectBalles.push_back(nouvelleBalle);
            }
            b.solide = 0;
            score += 10;
            break;
        }
    }
}

bool PlateformeCasseBrique::tick() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) 
            abandon = true;

        if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {
            switch (event.key.keysym.sym) {
                case SDLK_ESCAPE: 
                    abandon = true; 
                    break;
                case SDLK_SPACE:
                    if (vies > 0 && !victory()) {
                        pause = !pause;
                        if (pause) monPlateau.vitesse = 0;
                    }
                    break;
                case SDLK_r: 
                    restart(); 
                    break;
                default: break;
            }
        }
    }

    const Uint8 *touches = SDL_GetKeyboardState(nullptr);

    if (!pause && !gameOver() && !victory()) {

        monPlateau.vitesse = 0;

        if (touches[SDL_SCANCODE_LEFT]) 
            monPlateau.vitesse -= ReglageJeu::V_PLATEAU;

        if (touches[SDL_SCANCODE_RIGHT]) 
            monPlateau.vitesse += ReglageJeu::V_PLATEAU;
        miseAjourPosPlateau();

        // Ne traiter que les balles presentes au debut de cette frame.
        // std::list conserve les iterateurs quand une nouvelle balle est ajoutee.
        const std::size_t nombreBalles = monVectBalles.size();
        auto it = monVectBalles.begin();

        for (std::size_t i = 0; i < nombreBalles; ++i) {
            Balle &b = *it++;
            b.x += b.vDirX;
            b.y += b.vDirY;
            miseAjourVectVitesse(b);
            if (b.y - ReglageJeu::LARGEUR_BALLE > ReglageJeu::HAUTEUR_FENETRE)
                b.estPerdue = true;
        }

        monVectBalles.remove_if(Balle::ballePerdue);

        if (monVectBalles.empty() && vies > 0) {
            --vies;
            initTimedText();
            if (vies > 0) 
                initJoueurBalle();
        }
    }

    SDL_SetRenderDrawColor(monRenderer, ReglageJeu::COL_BG.r, ReglageJeu::COL_BG.g, ReglageJeu::COL_BG.b, 255);
    SDL_RenderClear(monRenderer);
    
    for (const auto &b : monVectBalles) 
        b.render(monRenderer);
    
    monPlateau.render(monRenderer);

    for (const auto &b : monVectBriques)
        if (b.solide > 0) 
            b.render(monRenderer);

    SDL_SetRenderDrawColor(monRenderer, 240, 100, 80, 255);

    for (int i = 0; i < vies; ++i) {
        SDL_Rect vie = {20 + i * 50, ReglageJeu::HAUTEUR_FENETRE - 20, 40, 10};
        SDL_RenderFillRect(monRenderer, &vie);
    }

    showText("FreeSans.ttf", "Score : " + std::to_string(score), ReglageJeu::LARGEUR_FENETRE - 150, ReglageJeu::HAUTEUR_FENETRE - 25, {255, 250, 25, 255});

    showTimedText();

    if (pause) {
        showText("FreeSans.ttf", "PAUSE", ReglageJeu::LARGEUR_FENETRE / 2, ReglageJeu::HAUTEUR_FENETRE / 2, {100, 150, 255, 255});
    }

    SDL_RenderPresent(monRenderer);
    return !abandon;
}

void fillCircle(SDL_Renderer *renderer, int x, int y, int radius, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    for (int w = 0; w < radius * 2; ++w) {
        for (int h = 0; h < radius * 2; ++h) {
            int dx = radius - w;
            int dy = radius - h;
            if (dx * dx + dy * dy <= radius * radius)
                SDL_RenderDrawPoint(renderer, x + dx, y + dy);
        }
    }
}

bool PlateformeCasseBrique::victory() const {
    for (const auto &b : monVectBriques) {
        if (b.solide > 0) 
            return false;
    }
    return true;
}

void PlateformeCasseBrique::initTimedText() {
    const std::string messages[] = {
        "OUCH !", "AIE !", "AH !"
    };

    const SDL_Color couleurs[] = {
        {255, 0, 0, 255}, {255, 220, 0, 255}, {0, 100, 255, 255}
    };

    int choix = std::rand() % 5;
    messageVie = messages[choix];
    couleurMessage = couleurs[choix];
    rotationMessage = std::rand() % 61 - 30;
    tempsMessage = SDL_GetTicks();
    afficherMessage = true;
}

void PlateformeCasseBrique::showTimedText() {
    if (!afficherMessage) 
        return;

    if (SDL_GetTicks() - tempsMessage >= 2000) {
        afficherMessage = false;
        return;
    }

    showTextRotated(messageVie, 30, ReglageJeu::LARGEUR_FENETRE / 2, ReglageJeu::HAUTEUR_FENETRE / 2, couleurMessage, rotationMessage);
}

void PlateformeCasseBrique::showText(std::string font, std::string texte, int x, int y, SDL_Color color) {
    TTF_Font *police = TTF_OpenFont(font.c_str(), 30);

    if (!police) {
        std::cerr << "Erreur police : " << TTF_GetError() << '\n';
        return;
    }

    SDL_Surface *surface = TTF_RenderText_Solid(police, texte.c_str(), color);

    if (surface) {
        SDL_Texture *texture = SDL_CreateTextureFromSurface(monRenderer, surface);

        if (texture) {
            SDL_Rect position = {x, y, surface->w, surface->h};
            SDL_RenderCopy(monRenderer, texture, nullptr, &position);
            SDL_DestroyTexture(texture);
        }

        SDL_FreeSurface(surface);
    }

    TTF_CloseFont(police);
}

void PlateformeCasseBrique::showTextRotated(const std::string &texte, int taille,int centreX, int centreY, SDL_Color couleur, double angle) {
    TTF_Font *police = TTF_OpenFont("FreeSans.ttf", taille);

    if (!police) {
        std::cerr << "Erreur police : " << TTF_GetError() << '\n';
        return;
    }

    SDL_Surface *surface = TTF_RenderText_Solid(police, texte.c_str(), couleur);

    if (surface) {
        
        SDL_Texture *texture = SDL_CreateTextureFromSurface(monRenderer, surface);

        if (texture) {
            SDL_Rect position = {centreX - surface->w / 2, centreY - surface->h / 2, surface->w, surface->h};
            SDL_RenderCopyEx(monRenderer, texture, nullptr, &position, angle, nullptr, SDL_FLIP_NONE);
            SDL_DestroyTexture(texture);
        }

        SDL_FreeSurface(surface);
    }

    TTF_CloseFont(police);
}

void PlateformeCasseBrique::restart() {
    score = 0;
    vies = 3;
    pause = false;
    abandon = false;
    afficherMessage = false;
    monPlateau.vitesse = 0;
    monVectBalles.clear();
    initJoueurBalle();
    initBriques();
}