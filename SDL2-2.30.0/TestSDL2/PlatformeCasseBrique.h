#ifndef CASSE_BRIQUE_HEADER
#define CASSE_BRIQUE_HEADER

#include <string>
#include <vector>
#include <list>
#include <SDL.h>

void fillCircle(SDL_Renderer *renderer, int x, int y, int radius, SDL_Color color);

struct ReglageJeu {
    static const int LARGEUR_FENETRE = 1020;
    static const int HAUTEUR_FENETRE = 640;
    static const int V_PLATEAU = 6;
    static const int EPAISSEUR_PLATEAU = 20;
    static const int LARGEUR_PLATEAU = 90;
    static const int LARGEUR_BALLE = 10;
    static const int LONGUEUR_BRIQUE = 60;
    static const int EPAISSEUR_BRIQUE = 20;
    static const int ESPACE_BRIQUE = 20;
    static constexpr SDL_Color COL_BG {240, 200, 200, 255};
};

class PlateformeCasseBrique {
    struct Balle {
        double x = 0;
        double y = 0;
        double vDirX = 0;
        double vDirY = 0;
        bool estPerdue = false;
        SDL_Color c {250, 20, 20, 255};
        void render(SDL_Renderer *r) const {
            fillCircle(r, static_cast<int>(x), static_cast<int>(y), ReglageJeu::LARGEUR_BALLE, c);
        }
        static bool ballePerdue(const Balle &b) { return b.estPerdue; }
    };

    struct PlateauJeu {
        int x = 0;
        int y = 0;
        float vitesse = 0;
        int largeur = ReglageJeu::LARGEUR_PLATEAU;
        int epaisseur = ReglageJeu::EPAISSEUR_PLATEAU;
        void render(SDL_Renderer *r) const {
            SDL_SetRenderDrawColor(r, 240, 100, 80, 255);
            SDL_Rect rec = {x, y, largeur, epaisseur};
            SDL_RenderFillRect(r, &rec);
        }
        bool collision(const Balle &b) const {
            return b.x + ReglageJeu::LARGEUR_BALLE >= x &&
                   b.x - ReglageJeu::LARGEUR_BALLE <= x + largeur &&
                   b.y + ReglageJeu::LARGEUR_BALLE >= y &&
                   b.y - ReglageJeu::LARGEUR_BALLE <= y + epaisseur;
        }
    };

    struct Brique {
        int x = 0;
        int y = 0;
        int solide = 1;
        int hauteur = ReglageJeu::EPAISSEUR_BRIQUE;
        int largeur = ReglageJeu::LONGUEUR_BRIQUE;
        void render(SDL_Renderer *r) const {
            if (solide == 2) SDL_SetRenderDrawColor(r, 255, 220, 0, 255);
            else SDL_SetRenderDrawColor(r, 100, 150, 250, 255);
            SDL_Rect rec = {x, y, largeur, hauteur};
            SDL_RenderFillRect(r, &rec);
        }
        bool collision(const Balle &b) const {
            SDL_Rect rectBrique = {x, y, largeur, hauteur};
            SDL_Rect rectBalle = {
                static_cast<int>(b.x - ReglageJeu::LARGEUR_BALLE),
                static_cast<int>(b.y - ReglageJeu::LARGEUR_BALLE),
                ReglageJeu::LARGEUR_BALLE * 2,
                ReglageJeu::LARGEUR_BALLE * 2
            };
            return SDL_HasIntersection(&rectBrique, &rectBalle);
        }
    };

    std::vector<Brique> monVectBriques;
    std::list<Balle> monVectBalles;
    PlateauJeu monPlateau;
    SDL_Renderer *monRenderer;
    bool abandon = false;
    int vies = 3;
    int score = 0;

    bool pause = false;
    bool afficherMessage = false;
    std::string messageVie;
    SDL_Color couleurMessage {255, 0, 0, 255};
    double rotationMessage = 0;
    Uint32 tempsMessage = 0;

public:
    explicit PlateformeCasseBrique(SDL_Renderer *renderer);
    bool tick();
    void miseAjourPosPlateau();
    void initJoueurBalle();
    void miseAjourVectVitesse(Balle &uneBalle);
    void initBriques();

    bool gameOver() const { return vies <= 0 || abandon; }
    int getScore() const { return score; }

    /*Fonctions ajoutées en plus par moi*/
    bool victory() const;
    void restart();
    void initTimedText();
    void showTimedText();
    void showText(std::string font, std::string texte, int x, int y, SDL_Color color);
    void showTextRotated(const std::string &texte, int taille, int centreX, int centreY, SDL_Color couleur, double angle);
};

#endif
