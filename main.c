#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LARGEUR 1280
#define HAUTEUR 720
#define NOMBRE_BOUTONS 3

#define MAX_CLANS 3
#define MAX_LIONS_PAR_CLAN 20
#define AGE_ADULTE_LION 1500
#define NOMBRE_LIONS_ERRANTS 2

#define NOMBRE_GAZELLES 35
#define MAX_GAZELLES 100

#define GAZELLE_ADULTE 0
#define FAON 1

#define AGE_ADULTE_GAZELLE 1200

#define AGE_MORT_LION 7000
#define AGE_VIEUX_LION 5000

#define AGE_MORT_GAZELLE 3500
#define AGE_VIEUX_GAZELLE 2800

#define NOMBRE_HERBES 250

typedef struct                  // Déclaration d'une structure Bouton
{
    SDL_Rect rectangle;         // Zone du bouton (position + taille)
    const char *texte;          // Texte affiché dans le bouton
} Bouton;                       // Nom de la structure

typedef enum                     // Enumération représentant les différents états du jeu
{
    MENU,                        // État du menu principal
    INTRO,                       // État de l’introduction narrative
    SIMULATION,                  // État de la simulation
    REGLAGES,                    // Etat de réglage
    QUITTER                      // État de fermeture
} EtatJeu;                       // Nom du type énuméré

typedef struct                   // Structure représentant une étape du dialogue d’introduction
{
    const char *texte;           // Texte du dialogue
    const char *cheminImage;     // Chemin de l’image associée à ce dialogue
    SDL_Texture *image;          // Texture déjà chargée de cette image
} DialogueIntro;                 // Nom de la structure

typedef struct
{
    const char *nom;      // Nom de l'espèce affichée
    int nombreVivants;   // Nombre d'individus vivants

} EspeceHUD;

// ================= DIRECTIONS =================

#define HAUT 0
#define BAS 1
#define GAUCHE 2
#define DROITE 3

// ================= SEXE =================

#define MALE 0
#define FEMELLE 1

#define LION_ADULTE 0
#define LIONCEAU 1

// ================= LION =================

typedef struct
{
    float x;
    float y;

    int largeur;     // largeur d'affichage du lion
    int hauteur;     // hauteur d'affichage du lion

    float vitesse;
    float vitesseX;    // déplacement horizontal du lion
    float vitesseY;    // déplacement vertical du lion

    int direction;
    int tempsChangementDirection;

    int vivant;

    int faim;
    int energie;
    int age;
    int compteurFaim;                 

    int sexe;
    int typeAge;
    int tempsReproduction; // temps avant de pouvoir se reproduire à nouveau

    SDL_Texture *face;
    SDL_Texture *dos;
    SDL_Texture *gauche;
    SDL_Texture *droite;

    SDL_Texture *attaque;
    SDL_Texture *dormir;
    SDL_Texture *manger;

} Lion;

// ================= GAZELLE =================

typedef struct
{
    float x;                         // position horizontale
    float y;                         // position verticale

    int largeur;                     // largeur affichée
    int hauteur;                     // hauteur affichée

    float vitesse;                   // vitesse normale
    float vitesseX;                  // déplacement horizontal
    float vitesseY;                  // déplacement vertical

    int direction;                   // direction visuelle gauche/droite
    int tempsChangementDirection;    // temps avant changement de direction

    int vivant;                      // 1 = vivante, 0 = morte

    int faim;                        // niveau de faim
    int energie;                     // énergie
    int age;                         // âge
    int compteurFaim;                 // ralentit l'augmentation de la faim

    int sexe;                        // MALE ou FEMELLE
    int typeAge;                     // GAZELLE_ADULTE ou FAON
    int tempsReproduction;           // temps avant de pouvoir se reproduire à nouveau

    SDL_Texture *droite;             // texture normale
    SDL_Texture *gauche;             // texture retournée avec SDL

} Gazelle;

// ================= HERBE =================

typedef struct
{
    float x;              // position horizontale de l'herbe
    float y;              // position verticale de l'herbe

    int largeur;          // largeur affichée de l'herbe
    int hauteur;          // hauteur affichée de l'herbe

    int disponible;       // 1 = visible, 0 = mangée
    int tempsRepousse;    // temps restant avant réapparition

    SDL_Texture *texture; // image de l'herbe

} Herbe;

// ================= MONDE =================

typedef struct
{
    int largeur;
    int hauteur;

} Monde;

// ================= CLAN =================

typedef struct
{
    Lion lions[20];

    int nombreLions;

} Clan;

// ================= SIMULATION =================

typedef struct
{
    Clan clans[MAX_CLANS];           // tableau des clans

    int nombreClans;                 // nombre de clans

    Monde monde;                     // monde de la simulation

    Herbe herbes[NOMBRE_HERBES];     // tableau des herbes
    int nombreHerbes;                // nombre d'herbes

    Gazelle gazelles[MAX_GAZELLES];  // tableau des gazelles
    int nombreGazelles;              // nombre de gazelles

} Simulation;

// ================= PROTOTYPES =================

// Crée et initialise toute la simulation : monde, clans et premiers lions
Simulation initialiserSimulation(void);

// Crée un lion avec une position, un sexe, des statistiques et des textures vides
Lion initialiserLion(float x, float y, int sexe);

// Affiche un lion à l'écran selon sa position, sa taille et sa direction
void afficherLion(SDL_Renderer *renderer, Lion lion);

// Met à jour le déplacement d'un lion et gère les bords de l'écran
void mettreAJourLion(Lion *lion);

// Le lion cherche une gazelle proche et la poursuit s'il a faim
void lionChasseGazelle(Lion *lion, Gazelle gazelles[], int nombreGazelles);

// Initialise toutes les herbes avec des positions aléatoires et une texture
void initialiserHerbes(Simulation *simulation, SDL_Texture *textureHerbe);

// Affiche une herbe si elle est disponible
void afficherHerbe(SDL_Renderer *renderer, Herbe herbe);

// Gère la repousse d'une herbe lorsqu'elle a été mangée
void mettreAJourHerbe(Herbe *herbe);

// Crée une gazelle avec une position, un sexe et un âge donné
Gazelle initialiserGazelle(float x, float y, int sexe, int typeAge);

// Initialise toutes les gazelles de départ
void initialiserGazelles(Simulation *simulation);

// Affiche une gazelle si elle est vivante
void afficherGazelle(SDL_Renderer *renderer, Gazelle gazelle);

// Met à jour le déplacement d'une gazelle et gère les bords de l'écran
void mettreAJourGazelle(Gazelle *gazelle);

// La fuite des gazelles face aux lions
int gazelleFuitLions(Gazelle *gazelle, Simulation *simulation);

// Vérifie si deux rectangles se touchent
int collisionRectangles(float x1, float y1, int w1, int h1,
                        float x2, float y2, int w2, int h2);

// Permet à une gazelle de manger une herbe si elle la touche
void gazelleMangeHerbe(Gazelle *gazelle, Herbe herbes[], int nombreHerbes);

// La gazelle cherche l'herbe la plus proche quand elle a faim
void gazelleChercheHerbe(Gazelle *gazelle, Herbe herbes[], int nombreHerbes);

// Compte le nombre total de lions vivants
int compterLionsVivants(Simulation *simulation);

// Compte le nombre total de gazelles vivantes
int compterGazellesVivantes(Simulation *simulation);

// Compte le nombre total d'herbes disponibles
int compterHerbesDisponibles(Simulation *simulation);

// Trie les espèces du plus grand nombre d'individus vers le plus petit
void trierEspecesParNombreDecroissant(EspeceHUD especes[], int nombreEspeces);

// Augmente la faim d'une gazelle, diminue son énergie et la tue si nécessaire
void gererFaimGazelle(Gazelle *gazelle);

// Augmente la faim d'un lion, diminue son énergie et le tue si nécessaire
void gererFaimLion(Lion *lion);

// Permet à un lion de manger une gazelle s'il la touche
void lionMangeGazelle(Lion *lion, Gazelle gazelles[], int nombreGazelles);

// Gère la reproduction des gazelles si un mâle et une femelle adultes sont proches
void reproduireGazelles(Simulation *simulation);

// Fait vieillir une gazelle et transforme un faon en adulte
void faireVieillirGazelle(Gazelle *gazelle, SDL_Texture *textureGazelleMale, SDL_Texture *textureGazelleFemelle);

// Gère la reproduction des lions si un mâle et une femelle adultes sont proches
void reproduireLions(Simulation *simulation, SDL_Texture *textureLionceau);

// Fait vieillir un lionceau et le transforme en adulte
void faireVieillirLion(Lion *lion, SDL_Texture *textureLion, SDL_Texture *textureLionne);

// Permet à une gazelle fatiguée de récupérer de l'énergie
void gererReposGazelle(Gazelle *gazelle);

// Permet à un lion fatigué de récupérer de l'énergie
void gererReposLion(Lion *lion);

// Régule automatiquement la population de lions pour éviter une surpopulation permanente
void regulerSurpopulationLions(Simulation *simulation);

// ================= INITIALISATION D'UN LION =================

Lion initialiserLion(float x, float y, int sexe)
{
    Lion lion;                                   // création d'une variable lion

    lion.x = x;                                  // position horizontale du lion
    lion.y = y;                                  // position verticale du lion

    lion.largeur = 54;                           // largeur du lion à l'écran
    lion.hauteur = 42;                           // hauteur du lion à l'écran

    lion.vitesse = 0.5;                          // vitesse de déplacement du lion
    lion.vitesseX = lion.vitesse;                // au départ, le lion va vers la droite
    lion.vitesseY = 0;                           // pas de déplacement vertical au départ

    lion.direction = DROITE;                     // direction de départ du lion

    // Temps avant le prochain changement de direction du lion
    // Valeur aléatoire entre 60 et 239 frames
    lion.tempsChangementDirection = 60 + rand() % 180;

    lion.vivant = 1;                             // 1 = vivant, 0 = mort

    lion.faim = 0;                               // niveau de faim initial
    lion.compteurFaim = 0;                       // compteur utilisé pour éviter que la faim monte trop vite
    lion.energie = 100;                          // énergie maximale au départ
    lion.age = 0;                                // âge initial

    lion.sexe = sexe;                            // sexe du lion reçu en paramètre
    lion.typeAge = LION_ADULTE;                  // par défaut, un lion créé est adulte
    lion.tempsReproduction = 0;                  // aucun délai au début

    lion.face = NULL;                            // texture face non chargée
    lion.dos = NULL;                             // texture dos non chargée
    lion.gauche = NULL;                          // texture gauche non chargée
    lion.droite = NULL;                          // texture droite non chargée

    lion.attaque = NULL;                         // texture attaque non chargée
    lion.dormir = NULL;                          // texture sommeil non chargée
    lion.manger = NULL;                          // texture manger non chargée

    return lion;                                 // retourne le lion créé
}

// ================= INITIALISATION D'UNE GAZELLE =================

Gazelle initialiserGazelle(float x, float y, int sexe, int typeAge)
{
    Gazelle gazelle;                              // création d'une gazelle

    gazelle.x = x;                                // position horizontale
    gazelle.y = y;                                // position verticale

    // ================= TAILLE =================

    // Si c'est un faon
    if (typeAge == FAON)
    {
        gazelle.largeur = 28;                     // plus petit qu'un adulte
        gazelle.hauteur = 22;
    }

    // Sinon adulte
    else
    {
        gazelle.largeur = 42;                     // plus petit qu'un lion
        gazelle.hauteur = 32;
    }

    // ================= DÉPLACEMENT =================

    gazelle.vitesse = 0.8;                        // plus rapide que les lions

    gazelle.vitesseX = gazelle.vitesse;           // déplacement initial
    gazelle.vitesseY = 0;

    gazelle.direction = DROITE;                   // direction de départ

    // Temps avant changement de direction
    gazelle.tempsChangementDirection = 40 + rand() % 120;

    // ================= ÉTAT =================

    gazelle.vivant = 1;                           // vivante au départ

    gazelle.faim = 0;                             // faim initiale
    gazelle.compteurFaim = 0;                     // compteur utilisé pour éviter que la faim monte trop vite
    gazelle.energie = 100;                        // énergie maximale
    gazelle.age = 0;                              // âge initial

    gazelle.sexe = sexe;                          // mâle ou femelle
    gazelle.typeAge = typeAge;                    // adulte ou faon
    gazelle.tempsReproduction = 0;                // la gazelle peut se reproduire immédiatement au début de la simulation

    // ================= TEXTURES =================

    gazelle.droite = NULL;                        // texture droite
    gazelle.gauche = NULL;                        // texture gauche

    return gazelle;                               // retourne la gazelle créée
}

// ================= INITIALISATION DES GAZELLES =================

void initialiserGazelles(Simulation *simulation)
{
    // Nombre total de gazelles dans la simulation
    simulation->nombreGazelles = NOMBRE_GAZELLES;

    // Création de chaque gazelle
    for (int i = 0; i < simulation->nombreGazelles; i++)
    {
        // Position horizontale aléatoire
        float x = rand() % (LARGEUR - 42);

        // Position verticale aléatoire
        float y = rand() % (HAUTEUR - 32);

        // Par défaut : gazelle adulte
        int typeAge = GAZELLE_ADULTE;

        // Par défaut : femelle
        int sexe = FEMELLE;

        // Les 5 premières gazelles sont des mâles adultes
        if (i < 5)
        {
            sexe = MALE;
            typeAge = GAZELLE_ADULTE;
        }

        // Les 3 dernières gazelles sont des faons
        else if (i >= simulation->nombreGazelles - 3)
        {
            sexe = FEMELLE;
            typeAge = FAON;
        }

        // Toutes les autres sont des femelles adultes
        else
        {
            sexe = FEMELLE;
            typeAge = GAZELLE_ADULTE;
        }

        // Création de la gazelle avec ses paramètres
        simulation->gazelles[i] = initialiserGazelle(x, y, sexe, typeAge);
    }
}
// ================= INITIALISATION DES HERBES =================

void initialiserHerbes(Simulation *simulation, SDL_Texture *textureHerbe)
{
    // Définit le nombre total d'herbes dans la simulation
    simulation->nombreHerbes = NOMBRE_HERBES;

    // Parcourt toutes les herbes du tableau
    for (int i = 0; i < simulation->nombreHerbes; i++)
    {
        // Largeur de l'herbe à l'écran
        simulation->herbes[i].largeur = 20;

        // Hauteur de l'herbe à l'écran
        simulation->herbes[i].hauteur = 16;

        // Position X aléatoire
        // On soustrait la largeur pour éviter que l'herbe dépasse à droite
        simulation->herbes[i].x = rand() % (LARGEUR - simulation->herbes[i].largeur);

        // Position Y aléatoire
        // On soustrait la hauteur pour éviter que l'herbe dépasse en bas
        simulation->herbes[i].y = rand() % (HAUTEUR - simulation->herbes[i].hauteur);

        // L'herbe est visible au départ
        simulation->herbes[i].disponible = 1;

        // Aucun temps de repousse au départ
        simulation->herbes[i].tempsRepousse = 0;

        // Texture utilisée pour afficher l'herbe
        simulation->herbes[i].texture = textureHerbe;
    }
}

// ================= INITIALISATION DE LA SIMULATION =================

Simulation initialiserSimulation(void)
{
    Simulation simulation;                       // création de la simulation

    simulation.monde.largeur = LARGEUR;          // largeur du monde
    simulation.monde.hauteur = HAUTEUR;          // hauteur du monde

    simulation.nombreClans = 1;                  // nombre de clans présents

    simulation.clans[0].nombreLions = 3;         // le premier clan contient 3 lions

    // création du premier lion (mâle)
    simulation.clans[0].lions[0] = initialiserLion(500, 350, MALE);

    // création du deuxième lion (femelle)
    simulation.clans[0].lions[1] = initialiserLion(560, 370, FEMELLE);

    // création du troisième lion (femelle)
    simulation.clans[0].lions[2] = initialiserLion(620, 390, FEMELLE);

    return simulation;                           // retourne la simulation complète
}

void afficherLion(SDL_Renderer *renderer, Lion lion)
{
    // Si le lion est mort, on ne l'affiche pas
    if (lion.vivant == 0)
    {
        return;
    }

    SDL_Rect rectangleLion;

    rectangleLion.x = (int)lion.x;
    rectangleLion.y = (int)lion.y;
    rectangleLion.w = lion.largeur;
    rectangleLion.h = lion.hauteur;

    // Si le lion va vers la gauche, on retourne l'image
    if (lion.direction == GAUCHE && lion.gauche != NULL)
    {
        SDL_RenderCopyEx(renderer, lion.gauche, NULL, &rectangleLion, 0, NULL, SDL_FLIP_HORIZONTAL);
    }

    // Sinon, image normale
    else if (lion.droite != NULL)
    {
        SDL_RenderCopy(renderer, lion.droite, NULL, &rectangleLion);
    }
}

// ================= AFFICHAGE D'UNE HERBE =================

void afficherHerbe(SDL_Renderer *renderer, Herbe herbe)
{
    if (herbe.disponible == 0)
    {
        return;
    }

    SDL_Rect rectangleHerbe;

    rectangleHerbe.x = (int)herbe.x;
    rectangleHerbe.y = (int)herbe.y;
    rectangleHerbe.w = herbe.largeur;
    rectangleHerbe.h = herbe.hauteur;

    SDL_RenderCopy(renderer, herbe.texture, NULL, &rectangleHerbe);
}

// ================= AFFICHAGE D'UNE GAZELLE =================

void afficherGazelle(SDL_Renderer *renderer, Gazelle gazelle)
{
    // Si la gazelle est morte, on ne l'affiche pas
    if (gazelle.vivant == 0)
    {
        return;
    }

    // Rectangle d'affichage de la gazelle
    SDL_Rect rectangleGazelle;

    // Position horizontale
    rectangleGazelle.x = (int)gazelle.x;

    // Position verticale
    rectangleGazelle.y = (int)gazelle.y;

    // Largeur affichée
    rectangleGazelle.w = gazelle.largeur;

    // Hauteur affichée
    rectangleGazelle.h = gazelle.hauteur;

    // Si la gazelle va vers la gauche, on retourne l'image
    if (gazelle.direction == GAUCHE && gazelle.gauche != NULL)
    {
        SDL_RenderCopyEx(
            renderer,
            gazelle.gauche,
            NULL,
            &rectangleGazelle,
            0,
            NULL,
            SDL_FLIP_HORIZONTAL
        );
    }

    // Sinon, on affiche l'image normale
    else if (gazelle.droite != NULL)
    {
        SDL_RenderCopy(
            renderer,
            gazelle.droite,
            NULL,
            &rectangleGazelle
        );
    }
}

// ================= MISE À JOUR D'UNE GAZELLE =================

void mettreAJourGazelle(Gazelle *gazelle)
{
        // Si la gazelle est morte, on ne fait rien
        if (gazelle->vivant == 0)
        {
            return;
        }

        // Le compteur diminue à chaque frame
        gazelle->tempsChangementDirection--;

        // Si la gazelle doit changer de direction
        if (gazelle->tempsChangementDirection <= 0)
        {
            // Direction horizontale aléatoire : -1, 0 ou 1
            int directionX = (rand() % 3) - 1;

            // Direction verticale aléatoire : -1, 0 ou 1
            int directionY = (rand() % 3) - 1;

            // Évite que la gazelle reste immobile
            if (directionX == 0 && directionY == 0)
            {
                directionX = 1;
            }

            // Applique la direction choisie
            gazelle->vitesseX = directionX * gazelle->vitesse;
            gazelle->vitesseY = directionY * gazelle->vitesse;

            // Si elle va vers la gauche
            if (gazelle->vitesseX < 0)
            {
                gazelle->direction = GAUCHE;
            }

            // Si elle va vers la droite
            else if (gazelle->vitesseX > 0)
            {
                gazelle->direction = DROITE;
            }

            // Nouveau temps avant changement de direction
            gazelle->tempsChangementDirection = 40 + rand() % 120;
        }

        // Déplacement réel de la gazelle
        gazelle->x = gazelle->x + gazelle->vitesseX;
        gazelle->y = gazelle->y + gazelle->vitesseY;

        // ================= GESTION DES BORDS =================


    // Si la gazelle touche le bord droit
    if(gazelle->x + gazelle->largeur >= LARGEUR)
    {
        // On la replace juste à l'intérieur
        gazelle->x = LARGEUR - gazelle->largeur;

        // On force un déplacement vers la gauche
        // pour éviter qu'elle reste bloquée dans le coin
        gazelle->vitesseX = -gazelle->vitesse;

        // Change la direction visuelle
        gazelle->direction = GAUCHE;
    }


    // Si la gazelle touche le bord gauche
    if(gazelle->x <= 0)
    {
        // On la replace correctement
        gazelle->x = 0;

        // Elle repart vers la droite
        gazelle->vitesseX = gazelle->vitesse;

        // Change la direction visuelle
        gazelle->direction = DROITE;
    }


    // Si la gazelle touche le haut
    if(gazelle->y <= 0)
    {
        // Replace dans l'écran
        gazelle->y = 0;

        // Redescend vers le centre
        gazelle->vitesseY = gazelle->vitesse;
    }


    // Si la gazelle touche le bas
    if(gazelle->y + gazelle->hauteur >= HAUTEUR)
    {
        // Replace dans l'écran
        gazelle->y = HAUTEUR - gazelle->hauteur;

        // Remonte vers l'intérieur
        gazelle->vitesseY = -gazelle->vitesse;
    }
}

// ================= FUITE DES GAZELLES DEVANT LES LIONS =================

int gazelleFuitLions(Gazelle *gazelle, Simulation *simulation)
{
    // Si la gazelle est morte, elle ne fuit pas
    if (gazelle->vivant == 0)
    {
        return 0;// pas de fuite
    }

    // Distance à partir de laquelle la gazelle détecte un lion
    float distanceDetection = 180.0;

    // Parcourt tous les clans
    for (int c = 0; c < simulation->nombreClans; c++)
    {
        // Parcourt tous les lions du clan
        for (int i = 0; i < simulation->clans[c].nombreLions; i++)
        {
            Lion *lion = &simulation->clans[c].lions[i];

            // Si le lion est mort, on l'ignore
            if (lion->vivant == 0)
            {
                continue;
            }

            // Différence de position entre la gazelle et le lion
            float dx = gazelle->x - lion->x;
            float dy = gazelle->y - lion->y;

            // Distance au carré
            float distanceCarree = dx * dx + dy * dy;

            // Si le lion est assez proche
            if (distanceCarree < distanceDetection * distanceDetection)
            {
                // La gazelle fuit dans la direction opposée au lion
                if (dx > 0)
                {
                    gazelle->vitesseX = gazelle->vitesse * 2.3;
                    gazelle->direction = DROITE;
                }
                else
                {
                    gazelle->vitesseX = -gazelle->vitesse * 2.3;
                    gazelle->direction = GAUCHE;
                }

                if (dy > 0)
                {
                    gazelle->vitesseY = gazelle->vitesse * 2.3;
                }
                else
                {
                    gazelle->vitesseY = -gazelle->vitesse * 2.3;
                }

                // Fuir fatigue la gazelle
                gazelle->energie--;

                if (gazelle->energie < 0)
                {
                    gazelle->energie = 0;
                }

                return 1;// fuite réussie
            }
        }
    }
    return 0;
}

// ================= MISE À JOUR D'UN LION =================

void mettreAJourLion(Lion *lion)
{
    // Si le lion est mort, on ne fait rien
    if (lion->vivant == 0)
    {
        return;
    }

    // Le compteur diminue à chaque frame
    lion->tempsChangementDirection--;

    // Si le lion doit changer de direction
    if (lion->tempsChangementDirection <= 0)
    {
        // Direction horizontale aléatoire : -1, 0 ou 1
        int directionX = (rand() % 3) - 1;

        // Direction verticale aléatoire : -1, 0 ou 1
        int directionY = (rand() % 3) - 1;

        // Évite que le lion ne reste totalement immobile
        if (directionX == 0 && directionY == 0)
        {
            directionX = 1;
        }

        // Applique la direction choisie
        lion->vitesseX = directionX * lion->vitesse;
        lion->vitesseY = directionY * lion->vitesse;

        // Si le lion va vers la gauche
        if (lion->vitesseX < 0)
        {
            lion->direction = GAUCHE;
        }

        // Si le lion va vers la droite
        else if (lion->vitesseX > 0)
        {
            lion->direction = DROITE;
        }

        // Nouveau temps avant le prochain changement
        lion->tempsChangementDirection = 60 + rand() % 180;
    }

    // Déplacement réel du lion
    lion->x = lion->x + lion->vitesseX;
    lion->y = lion->y + lion->vitesseY;

    // Bord droit
    if (lion->x + lion->largeur >= LARGEUR)
    {
        lion->x = LARGEUR - lion->largeur;
        lion->vitesseX = -lion->vitesse;
        lion->direction = GAUCHE;
    }

    // Bord gauche
    if (lion->x <= 0)
    {
        lion->x = 0;
        lion->vitesseX = lion->vitesse;
        lion->direction = DROITE;
    }

    // Bord haut
    if (lion->y <= 0)
    {
        lion->y = 0;
        lion->vitesseY = lion->vitesse;
    }

    // Bord bas
    if (lion->y + lion->hauteur >= HAUTEUR)
    {
        lion->y = HAUTEUR - lion->hauteur;
        lion->vitesseY = -lion->vitesse;
    }
}

// ================= CHASSE DES LIONS =================

void lionChasseGazelle(Lion *lion, Gazelle gazelles[], int nombreGazelles)
{
    // Si le lion est mort, il ne chasse pas
    if (lion->vivant == 0)
    {
        return;
    }

    // Si le lion n'a pas encore assez faim,
    // il continue sa vie normale
    if (lion->faim < 75)
    {
        return;
    }

    // Pointeur vers la gazelle cible
    Gazelle *cible = NULL;

    // Distance maximale de recherche
    // On utilise distance² pour éviter sqrt()
    float meilleureDistance = 200 * 200;

    // Parcourt toutes les gazelles
    for (int i = 0; i < nombreGazelles; i++)
    {
        // Ignore les gazelles mortes
        if (gazelles[i].vivant == 0)
        {
            continue;
        }

        // Différence horizontale
        float dx = gazelles[i].x - lion->x;

        // Différence verticale
        float dy = gazelles[i].y - lion->y;

        // Distance²
        float distanceCarree = dx * dx + dy * dy;

        // Si cette gazelle est plus proche
        if (distanceCarree < meilleureDistance)
        {
            // Nouvelle meilleure distance
            meilleureDistance = distanceCarree;
            // Devient la cible
            cible = &gazelles[i];
        }
    }

    // Si aucune cible trouvée
    if (cible == NULL)
    {
        return;
    }

    // Nouvelle différence avec la cible choisie
    float dx = cible->x - lion->x;
    float dy = cible->y - lion->y;

    // Si la cible est à droite
    if (dx > 0)
    {
        // Le lion accélère
        lion->vitesseX = lion->vitesse * 1.6;
        // Change direction visuelle
        lion->direction = DROITE;
    }

    // Sinon cible à gauche
    else
    {
        lion->vitesseX = -lion->vitesse * 1.6;
        lion->direction = GAUCHE;
    }

    // Déplacement vertical

    if (dy > 0)
    {
        lion->vitesseY = lion->vitesse * 1.6;
    }
    else
    {
        lion->vitesseY = -lion->vitesse * 1.6;
    }

    // Courir fatigue le lion
    lion->energie--;

    // Empêche énergie négative
    if (lion->energie < 0)
    {
        lion->energie = 0;
    }
}

// ================= MISE À JOUR D'UNE HERBE =================

void mettreAJourHerbe(Herbe *herbe)
{
    // Si l'herbe est actuellement disponible
    if (herbe->disponible == 1)
    {
        // On ne fait rien
        // L'herbe reste affichée
        return;
    }

    // Le temps avant repousse diminue à chaque frame
    herbe->tempsRepousse--;

    // Si le temps de repousse est terminé
    if (herbe->tempsRepousse <= 0)
    {
        // Nouvelle position X aléatoire
        // On utilise herbe->largeur pour éviter que l'herbe dépasse à droite
        herbe->x = rand() % (LARGEUR - herbe->largeur);

        // Nouvelle position Y aléatoire
        // On utilise herbe->hauteur pour éviter que l'herbe dépasse en bas
        herbe->y = rand() % (HAUTEUR - herbe->hauteur);

        // L'herbe redevient disponible
        herbe->disponible = 1;
    }
}

// ================= COLLISION ENTRE DEUX RECTANGLES =================

int collisionRectangles(float x1, float y1, int w1, int h1,
                        float x2, float y2, int w2, int h2)
{
    if (x1 < x2 + w2 &&
        x1 + w1 > x2 &&
        y1 < y2 + h2 &&
        y1 + h1 > y2)
    {
        return 1;
    }

    return 0;
}

// ================= GAZELLE MANGE L'HERBE =================

void gazelleMangeHerbe(Gazelle *gazelle, Herbe herbes[], int nombreHerbes)
{
    // Si la gazelle est morte, elle ne mange pas
    if (gazelle->vivant == 0)
    {
        return;
    }

    // Parcourt toutes les herbes
    for (int i = 0; i < nombreHerbes; i++)
    {
        // Si l'herbe est déjà mangée, on l'ignore
        if (herbes[i].disponible == 0)
        {
            continue;
        }

        // Vérifie si la gazelle touche l'herbe
        if (collisionRectangles(
                gazelle->x,
                gazelle->y,
                gazelle->largeur,
                gazelle->hauteur,
                herbes[i].x,
                herbes[i].y,
                herbes[i].largeur,
                herbes[i].hauteur))
        {
            // L'herbe disparaît
            herbes[i].disponible = 0;

            // Elle repoussera après environ 5 secondes si tu es à 60 FPS
            herbes[i].tempsRepousse = 60;

            // La gazelle récupère de l'énergie
            gazelle->energie = gazelle->energie + 35;

            // On bloque l'énergie à 100 maximum
            if (gazelle->energie > 100)
            {
                gazelle->energie = 100;
            }

            // Sa faim diminue
            gazelle->faim = gazelle->faim - 60;

            // On empêche la faim de devenir négative
            if (gazelle->faim < 0)
            {
                gazelle->faim = 0;
            }

            // Une gazelle mange une seule herbe à la fois
            break;
        }
    }
}

// ================= GAZELLE CHERCHE L'HERBE =================

void gazelleChercheHerbe(Gazelle *gazelle, Herbe herbes[], int nombreHerbes)
{
    // Si la gazelle est morte, elle ne cherche pas à manger
    if (gazelle->vivant == 0)
    {
        return;
    }

    // Si elle n'a pas assez faim, elle continue son déplacement normal
    if (gazelle->faim < 35)
    {
        return;
    }

    // Pointeur vers l'herbe la plus proche
    Herbe *cible = NULL;

    // Distance maximale de recherche
    float meilleureDistance = 300 * 300;

    // Parcourt toutes les herbes
    for (int i = 0; i < nombreHerbes; i++)
    {
        // Ignore l'herbe déjà mangée
        if (herbes[i].disponible == 0)
        {
            continue;
        }

        // Différence horizontale entre la gazelle et l'herbe
        float dx = herbes[i].x - gazelle->x;

        // Différence verticale entre la gazelle et l'herbe
        float dy = herbes[i].y - gazelle->y;

        // Distance au carré
        float distanceCarree = dx * dx + dy * dy;

        // Si cette herbe est la plus proche pour l'instant
        if (distanceCarree < meilleureDistance)
        {
            meilleureDistance = distanceCarree;
            cible = &herbes[i];
        }
    }

    // Si aucune herbe trouvée
    if (cible == NULL)
    {
        return;
    }

    // Différence avec l'herbe cible
    float dx = cible->x - gazelle->x;
    float dy = cible->y - gazelle->y;

    // La gazelle va vers la droite
    if (dx > 0)
    {
        gazelle->vitesseX = gazelle->vitesse;
        gazelle->direction = DROITE;
    }
    else
    {
        gazelle->vitesseX = -gazelle->vitesse;
        gazelle->direction = GAUCHE;
    }

    // Déplacement vertical vers l'herbe
    if (dy > 0)
    {
        gazelle->vitesseY = gazelle->vitesse;
    }
    else
    {
        gazelle->vitesseY = -gazelle->vitesse;
    }
}

// ================= LION MANGE GAZELLE =================

void lionMangeGazelle(Lion *lion, Gazelle gazelles[], int nombreGazelles)
{
    // Si le lion est mort, il ne peut pas manger
    if (lion->vivant == 0)
    {
        return;
    }

    if (lion->faim < 75)
    {
        return;
    }

    // Parcourt toutes les gazelles
    for (int i = 0; i < nombreGazelles; i++)
    {
        // Si la gazelle est déjà morte, on l'ignore
        if (gazelles[i].vivant == 0)
        {
            continue;
        }
        
        // Les lions ne mangent pas les faon ( réaliste d'après un reportage )
        if (gazelles[i].typeAge == FAON)
        {
            continue;
        }

        // Vérifie si le lion touche la gazelle
        if (collisionRectangles(
                lion->x,
                lion->y,
                lion->largeur,
                lion->hauteur,
                gazelles[i].x,
                gazelles[i].y,
                gazelles[i].largeur,
                gazelles[i].hauteur
            ))
        {
            // La gazelle meurt
            gazelles[i].vivant = 0;

            // Le lion récupère un peu d'énergie
            lion->energie = lion->energie + 15;

            // On limite l'énergie à 100
            if(lion->energie > 100)
            {
                lion->energie = 100;
            }

            // Le lion est complètement rassasié
            lion->faim = 0;

            // Un lion mange une seule gazelle à la fois
            break;
        }
    }
}

/* Fonction qui vérifie si la souris est dans un rectangle */
int sourisDansRectangle(int xSouris, int ySouris, SDL_Rect rectangle)
{
    // Vérifie si la position de la souris est dans les limites du rectangle
    if (xSouris >= rectangle.x &&                      // souris à droite du bord gauche
        xSouris <= rectangle.x + rectangle.w &&        // souris à gauche du bord droit
        ySouris >= rectangle.y &&                      // souris en dessous du bord haut
        ySouris <= rectangle.y + rectangle.h)          // souris au dessus du bord bas
    {
        return 1;                                      // oui → la souris est dedans
    }

    return 0;                                          // sinon → non
}

/* Fonction qui transforme un texte en texture SDL */
SDL_Texture *creerTextureTexte(
    SDL_Renderer *renderer,    // moteur de rendu (GPU)
    TTF_Font *police,          // police utilisée
    const char *texte,         // texte à afficher
    SDL_Color couleur,         // couleur du texte
    int *largeur,              // pointeur pour récupérer la largeur du texte
    int *hauteur               // pointeur pour récupérer la hauteur du texte
)
{
    SDL_Surface *surface = TTF_RenderUTF8_Blended(police, texte, couleur); // création image du texte (CPU)

    if (surface == NULL)                                                  // si erreur
    {
        printf("Erreur TTF : %s\n", TTF_GetError());                       // afficher erreur
        return NULL;                                                      // arrêter fonction
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface); // conversion en texture (GPU)

    if (texture == NULL)                                                  // si erreur
    {
        printf("Erreur Texture : %s\n", SDL_GetError());                  // afficher erreur
        SDL_FreeSurface(surface);                                         // libérer surface
        return NULL;                                                      // arrêter fonction
    }

    *largeur = surface->w;                                                // récupérer largeur texte
    *hauteur = surface->h;                                                // récupérer hauteur texte

    SDL_FreeSurface(surface);                                             // libérer surface inutile

    return texture;                                                       // retourner texture
}

/* Crée une texture texte avec retour à la ligne automatique */
SDL_Texture *creerTextureTexteWrap(
    SDL_Renderer *renderer,
    TTF_Font *police,
    const char *texte,
    SDL_Color couleur,
    int largeurMax,
    int *largeur,
    int *hauteur)
{
    SDL_Surface *surface = TTF_RenderUTF8_Blended_Wrapped(police, texte, couleur, largeurMax);

    if (surface == NULL)
    {
        printf("Erreur wrap : %s\n", TTF_GetError());
        return NULL;
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);

    if (texture == NULL)
    {
        printf("Erreur texture : %s\n", SDL_GetError());
        SDL_FreeSurface(surface);
        return NULL;
    }

    *largeur = surface->w;
    *hauteur = surface->h;

    SDL_FreeSurface(surface);

    return texture;
}

/* Charge une image */
SDL_Texture *chargerImage(SDL_Renderer *renderer, const char *chemin)
{
    SDL_Texture *texture = IMG_LoadTexture(renderer, chemin);

    if (texture == NULL)
    {
        printf("Erreur image : %s\n", IMG_GetError());
    }

    return texture;
}

// ================= COMPTER LES LIONS VIVANTS =================

int compterLionsVivants(Simulation *simulation)
{
    int compteur = 0; // Variable qui stocke le nombre de lions vivants

    // Parcourt tous les clans de la simulation
    for (int c = 0; c < simulation->nombreClans; c++)
    {
        // Parcourt tous les lions du clan courant
        for (int i = 0; i < simulation->clans[c].nombreLions; i++)
        {
            // Si le lion est vivant
            if (simulation->clans[c].lions[i].vivant == 1)
            {
                compteur++; // On ajoute 1 au compteur
            }
        }
    }

    return compteur; // Retourne le nombre total de lions vivants
}


// ================= COMPTER LES GAZELLES VIVANTES =================

int compterGazellesVivantes(Simulation *simulation)
{
    int compteur = 0; // Variable qui stocke le nombre de gazelles vivantes

    // Parcourt toutes les gazelles de la simulation
    for (int i = 0; i < simulation->nombreGazelles; i++)
    {
        // Si la gazelle est vivante
        if (simulation->gazelles[i].vivant == 1)
        {
            compteur++; // On ajoute 1 au compteur
        }
    }

    return compteur; // Retourne le nombre total de gazelles vivantes
}


// ================= COMPTER LES HERBES DISPONIBLES =================

int compterHerbesDisponibles(Simulation *simulation)
{
    int compteur = 0; // Variable qui stocke le nombre d'herbes visibles

    // Parcourt toutes les herbes de la simulation
    for (int i = 0; i < simulation->nombreHerbes; i++)
    {
        // Si l'herbe est disponible, donc pas encore mangée
        if (simulation->herbes[i].disponible == 1)
        {
            compteur++; // On ajoute 1 au compteur
        }
    }

    return compteur; // Retourne le nombre total d'herbes disponibles
}


// ================= TRI DES ESPECES PAR NOMBRE DÉCROISSANT =================

void trierEspecesParNombreDecroissant(EspeceHUD especes[],int nombreEspeces)
{
    // Première boucle : choisit une case du tableau
    for (int i = 0; i < nombreEspeces - 1; i++)
    {
        // Deuxième boucle : compare avec les cases suivantes
        for (int j = i + 1; j < nombreEspeces; j++)
        {
            // Si l'espèce suivante a plus d'individus que l'espèce actuelle
            if (especes[j].nombreVivants > especes[i].nombreVivants)
            {
                EspeceHUD temp; // Variable temporaire pour faire l'échange

                temp = especes[i];       // On sauvegarde l'espèce actuelle
                especes[i] = especes[j]; // On met la plus grande devant
                especes[j] = temp;       // On remet l'ancienne à la place suivante
            }
        }
    }
}

// ================= GÉRER LA FAIM D'UNE GAZELLE =================

void gererFaimGazelle(Gazelle *gazelle)
{
    if (gazelle->vivant == 0)
    {
        return;
    }

    gazelle->compteurFaim++;

    // La faim augmente seulement toutes les 60 frames
    if (gazelle->compteurFaim >= 120)
    {
        gazelle->compteurFaim = 0;

        gazelle->faim++;

        if (gazelle->faim > 100)
        {
            gazelle->faim = 100;
        }

        if (gazelle->faim >= 80)
        {
            gazelle->energie--;
        }

        if (gazelle->energie <= 0)
        {
            gazelle->energie = 0;
            gazelle->vivant = 0;
        }
    }

    if (gazelle->tempsReproduction > 0)
    {
        gazelle->tempsReproduction--;
    }
}

// ================= REPOS DES GAZELLES =================

void gererReposGazelle(Gazelle *gazelle)
{
    // Si la gazelle est morte, elle ne se repose pas
    if (gazelle->vivant == 0)
    {
        return;
    }

    // Si son énergie est faible
    if (gazelle->energie < 30)
    {
        // Elle ralentit fortement
        gazelle->vitesseX = gazelle->vitesseX * 0.3;
        gazelle->vitesseY = gazelle->vitesseY * 0.3;

        // Elle récupère doucement
        gazelle->energie++;

        // L'énergie ne dépasse jamais 100
        if (gazelle->energie > 100)
        {
            gazelle->energie = 100;
        }
    }
}

// ================= FAIRE VIEILLIR UNE GAZELLE =================

void faireVieillirGazelle(Gazelle *gazelle, SDL_Texture *textureGazelleMale, SDL_Texture *textureGazelleFemelle)
{
    // Si la gazelle est morte, elle ne vieillit plus
    if (gazelle->vivant == 0)
    {
        return;
    }

    // L'âge augmente à chaque étape de simulation
    gazelle->age++;

    // gazelle âgée devient moins rapide
    if(gazelle->age >= AGE_VIEUX_GAZELLE)
    {
        gazelle->vitesse = 0.5;
    }

    // mort naturelle
    if(gazelle->age >= AGE_MORT_GAZELLE)
    {
        gazelle->vivant = 0;
        return;
    }

    // Si le faon devient adulte
    if (gazelle->typeAge == FAON &&
        gazelle->age >= AGE_ADULTE_GAZELLE)
    {
        // Devient adulte
        gazelle->typeAge = GAZELLE_ADULTE;

        // Taille adulte
        gazelle->largeur = 42;
        gazelle->hauteur = 32;

        // Si c'est un mâle
        if (gazelle->sexe == MALE)
        {
            gazelle->droite = textureGazelleMale;
            gazelle->gauche = textureGazelleMale;
        }

        // Sinon femelle
        else
        {
            gazelle->droite = textureGazelleFemelle;
            gazelle->gauche = textureGazelleFemelle;
        }

        // Peut se reproduire
        gazelle->tempsReproduction = 0;
    }
}

// ================= GÉRER LA FAIM D'UN LION =================

void gererFaimLion(Lion *lion)
{
    if (lion->vivant == 0)
    {
        return;
    }

    lion->compteurFaim++;

    // La faim augmente seulement toutes les 60 frames
    if (lion->compteurFaim >= 60)
    {
        lion->compteurFaim = 0;

        lion->faim++;

        if (lion->faim > 100)
        {
            lion->faim = 100;
        }

        if (lion->faim >= 80)
        {
            lion->energie--;
        }

        if (lion->energie <= 0)
        {
            lion->energie = 0;
            lion->vivant = 0;
        }
    }

    if (lion->tempsReproduction > 0)
    {
        lion->tempsReproduction--;
    }

    // Le lion vieillit seulement de temps en temps
    // Cela évite qu'il meure trop vite de vieillesse
    if(lion->compteurFaim % 5 == 0)
    {
        lion->age++;
    }

    // vieux lion : devient plus lent
    if(lion->age >= AGE_VIEUX_LION)
    {
        lion->vitesse = 0.3;
    }

    // mort naturelle
    if(lion->age >= AGE_MORT_LION)
    {
        lion->vivant = 0;
    }
}

// ================= REPOS DES LIONS =================

void gererReposLion(Lion *lion)
{
    // Si le lion est mort, il ne se repose pas
    if (lion->vivant == 0)
    {
        return;
    }

    // Si son énergie est faible
    if (lion->energie < 30)
    {
        // Il ralentit fortement
        lion->vitesseX = lion->vitesseX * 0.3;
        lion->vitesseY = lion->vitesseY * 0.3;

        // Il récupère doucement
        lion->energie++;

        // L'énergie ne dépasse jamais 100
        if (lion->energie > 100)
        {
            lion->energie = 100;
        }
    }
}

// ================= REPRODUCTION DES GAZELLES =================

void reproduireGazelles(Simulation *simulation)
{
    // Contient l'indice d'une place libre dans le tableau
    // -1 signifie : aucune place trouvée
    int caseLibre = -1;


    // Parcourt toutes les gazelles existantes
    for(int k=0 ; k<simulation->nombreGazelles ; k++)
    {
        // Si une gazelle est morte
        if(simulation->gazelles[k].vivant==0)
        {
            // On mémorise cette place vide
            caseLibre = k;

            // Inutile de continuer à chercher
            break;
        }
    }


    // Si aucune place libre n'existe
    // ET que le tableau est déjà plein
    if(caseLibre==-1 &&
    simulation->nombreGazelles>=MAX_GAZELLES)
    {
        return;
    }
    // Parcourt toutes les gazelles
    for (int i = 0; i < simulation->nombreGazelles; i++)
    {
        // Ignore les gazelles mortes
        if (simulation->gazelles[i].vivant == 0)
        {
            continue;
        }

        // Ignore les faons
        if (simulation->gazelles[i].typeAge == FAON)
        {
            continue;
        }

        // Ignore les gazelles qui doivent encore attendre
        if (simulation->gazelles[i].tempsReproduction > 0)
        {
            continue;
        }

        // Parcourt les autres gazelles
        for (int j = i + 1; j < simulation->nombreGazelles; j++)
        {
            // Ignore les gazelles mortes
            if (simulation->gazelles[j].vivant == 0)
            {
                continue;
            }

            // Ignore les faons
            if (simulation->gazelles[j].typeAge == FAON)
            {
                continue;
            }

            // Ignore les gazelles qui doivent encore attendre
            if (simulation->gazelles[j].tempsReproduction > 0)
            {
                continue;
            }

            // Il faut un mâle et une femelle
            if (simulation->gazelles[i].sexe == simulation->gazelles[j].sexe)
            {
                continue;
            }

            // Distance horizontale entre les deux gazelles
            float dx = simulation->gazelles[i].x - simulation->gazelles[j].x;

            // Distance verticale entre les deux gazelles
            float dy = simulation->gazelles[i].y - simulation->gazelles[j].y;

            // Distance au carré pour éviter sqrt
            float distanceCarree = dx * dx + dy * dy;

            // Si elles sont assez proches
            if (distanceCarree < 10000)
            {
                // Au-dessus de 70 gazelles, une naissance n'a lieu qu'une fois sur 10
                if(compterGazellesVivantes(simulation) > 70 && rand()%10 != 0)
                {
                    return;
                }

                // Position du bébé : près du premier parent
                float xBebe = simulation->gazelles[i].x + 20;
                float yBebe = simulation->gazelles[i].y + 20;

                // Sexe aléatoire du bébé
                int sexeBebe = rand() % 2;

                // Création du faon
                Gazelle bebe = initialiserGazelle(
                    xBebe,
                    yBebe,
                    sexeBebe,
                    FAON
                );

                // Héritage simple : vitesse moyenne des parents
                bebe.vitesse =
                    (simulation->gazelles[i].vitesse +
                     simulation->gazelles[j].vitesse) / 2.0;

                // Petite variation génétique
                bebe.vitesse += ((rand() % 21) - 10) / 100.0;

                // Les deux parents doivent attendre avant une nouvelle reproduction
                simulation->gazelles[i].tempsReproduction = 100;
                simulation->gazelles[j].tempsReproduction = 100;

                // Si une ancienne gazelle morte a libéré une place
                if(caseLibre!=-1)
                {
                    // Réutilise cette case vide
                    simulation->gazelles[caseLibre]=bebe;
                }
                else
                {
                    // Sinon ajoute à la fin du tableau
                    simulation->gazelles[simulation->nombreGazelles]=bebe;

                    // Une nouvelle case est utilisée
                    simulation->nombreGazelles++;
                }

                // On arrête pour éviter trop de naissances d'un coup
                return;
            }
        }
    }
}

// ================= REPRODUCTION DES LIONS =================

void reproduireLions(Simulation *simulation, SDL_Texture *textureLionceau)
{
    // Raccourci vers le clan principal
    Clan *clan = &simulation->clans[0];

    // Recherche une place libre laissée par un lion mort
    int caseLibre = -1;

    for(int k = 0 ; k < clan->nombreLions ; k++)
    {
        // Si un lion est mort, sa case peut être réutilisée
        if(clan->lions[k].vivant == 0)
        {
            caseLibre = k;
            break;
        }
    }

    // Si aucune case morte n'est disponible
    // et que le tableau est vraiment plein
    if(caseLibre == -1 && clan->nombreLions >= MAX_LIONS_PAR_CLAN)
    {
        return;
    }

    // Parcourt tous les lions
    for(int i=0 ; i<clan->nombreLions ; i++)
    {
        // Ignore les lions morts
        if(clan->lions[i].vivant==0)
        {
            continue;
        }

        // Ignore les lionceaux
        if(clan->lions[i].typeAge==LIONCEAU)
        {
            continue;
        }

        // Ignore les lions qui attendent avant une nouvelle reproduction
        if(clan->lions[i].tempsReproduction>0)
        {
            continue;
        }

        // Compare avec les autres lions
        for(int j=i+1 ; j<clan->nombreLions ; j++)
        {
            // Ignore les lions morts
            if(clan->lions[j].vivant==0)
            {
                continue;
            }

            // Ignore les lionceaux
            if(clan->lions[j].typeAge==LIONCEAU)
            {
                continue;
            }

            // Ignore ceux qui attendent encore
            if(clan->lions[j].tempsReproduction>0)
            {
                continue;
            }

            // Il faut obligatoirement un mâle et une femelle
            if(clan->lions[i].sexe==clan->lions[j].sexe)
            {
                continue;
            }

            // Distance horizontale entre les deux lions
            float dx =
            clan->lions[i].x -
            clan->lions[j].x;

            // Distance verticale
            float dy =
            clan->lions[i].y -
            clan->lions[j].y;

            // Distance au carré
            // évite d'utiliser sqrt()
            float distanceCarree =
            dx*dx + dy*dy;


            // ================= SAUVER L'ESPÈCE =================


            // Nombre actuel de lions vivants
            int nombreLions =
            compterLionsVivants(simulation);


            // Si l'espèce devient en danger
            if(nombreLions < 5)
            {
                // Les lions abandonnent leur comportement normal

                // Ils cherchent activement un partenaire
                // pour éviter l'extinction


                // Si le deuxième lion est à gauche
                if(dx>0)
                {
                    // Le premier lion accélère vers lui
                    clan->lions[i].vitesseX=-1.2;

                    // Le deuxième accélère aussi
                    clan->lions[j].vitesseX=1.2;
                }
                else
                {
                    // Même logique dans l'autre sens
                    clan->lions[i].vitesseX=1.2;

                    clan->lions[j].vitesseX=-1.2;
                }


                // Gestion verticale

                if(dy>0)
                {
                    clan->lions[i].vitesseY=-1.2;

                    clan->lions[j].vitesseY=1.2;
                }
                else
                {
                    clan->lions[i].vitesseY=1.2;

                    clan->lions[j].vitesseY=-1.2;
                }
            }


            // Population normale
            else
            {
                // Les lions gardent un comportement classique

                // Lion i se rapproche de j
                if(dx>0)
                {
                    clan->lions[i].vitesseX=-0.4;
                }
                else
                {
                    clan->lions[i].vitesseX=0.4;
                }


                if(dy>0)
                {
                    clan->lions[i].vitesseY=-0.4;
                }
                else
                {
                    clan->lions[i].vitesseY=0.4;
                }


                // Lion j se rapproche aussi
                if(dx>0)
                {
                    clan->lions[j].vitesseX=0.4;
                }
                else
                {
                    clan->lions[j].vitesseX=-0.4;
                }


                if(dy>0)
                {
                    clan->lions[j].vitesseY=0.4;
                }
                else
                {
                    clan->lions[j].vitesseY=-0.4;
                }
            }


            // ================= REPRODUCTION =================

            // Si les lions sont suffisamment proches
            if(distanceCarree<10000)
            {
                // Nombre actuel de lions vivants
                int nombreLions = compterLionsVivants(simulation);


                // ================= RÉGULATION DES LIONS =================

                // Si les lions sont très peu nombreux,
                // on autorise toujours la reproduction
                if(nombreLions < 6)
                {
                    // aucune restriction
                }

                // Entre 6 et 10 lions,
                // reproduction normale
                else if(nombreLions <= 10)
                {
                    // aucune restriction
                }

                // Entre 11 et 14 lions,
                // on ralentit un peu
                else if(nombreLions <= 14)
                {
                    // 1 naissance sur 4 seulement
                    if(rand()%4 != 0)
                    {
                        return;
                    }
                }

                // Entre 15 et 19 lions,
                // on ralentit fortement
                else if(nombreLions < MAX_LIONS_PAR_CLAN)
                {
                    // 1 naissance sur 12 seulement
                    if(rand()%12 != 0)
                    {
                        return;
                    }
                }

                // À 20 lions vivants,
                // aucune naissance
                else
                {
                    return;
                }

                // Si les lions sont peu nombreux, on autorise quand même la reproduction
                if(compterLionsVivants(simulation) > 5 && compterGazellesVivantes(simulation) < 10)
                {
                    return;
                }
                // Position du bébé près du parent
                float xBebe=
                clan->lions[i].x+25;

                float yBebe=
                clan->lions[i].y+25;

                // Sexe aléatoire :
                // 0=mâle
                // 1=femelle
                int sexeBebe=
                rand()%2;

                // Création du lionceau
                Lion bebe=
                initialiserLion
                (
                    xBebe,
                    yBebe,
                    sexeBebe
                );

                // Devient un lionceau
                bebe.typeAge=LIONCEAU;

                // Commence à l'âge 0
                bebe.age=0;

                // Taille plus petite
                bebe.largeur=36;
                bebe.hauteur=28;

                // Attribution image lionceau
                bebe.droite=textureLionceau;
                bebe.gauche=textureLionceau;


                // ================= GÉNÉTIQUE =================

                // Hérite vitesse moyenne parents
                bebe.vitesse=
                (
                    clan->lions[i].vitesse+
                    clan->lions[j].vitesse
                )/2.0;

                // Petite mutation génétique
                bebe.vitesse+=((rand()%21)-10)/100.0;

                // Temps d'attente avant nouvelle reproduction
                clan->lions[i].tempsReproduction=400;
                clan->lions[j].tempsReproduction=400;


                // Si une case morte existe, on la réutilise
                if(caseLibre != -1)
                {
                    clan->lions[caseLibre] = bebe;
                }
                else
                {
                    // Sinon on ajoute le lionceau à la fin
                    clan->lions[clan->nombreLions] = bebe;
                    clan->nombreLions++;
                }

                // Évite 15 bébés d'un coup
                return;
            }
        }
    }
}

// ================= FAIRE VIEILLIR UN LION =================

void faireVieillirLion(Lion *lion, SDL_Texture *textureLion, SDL_Texture *textureLionne)
{
    // Si mort
    if (lion->vivant == 0)
    {
        return;
    }

    // Lionceau devenu adulte
    if (lion->typeAge == LIONCEAU &&
        lion->age >= AGE_ADULTE_LION)
    {
        lion->typeAge = LION_ADULTE;

        // Taille adulte
        lion->largeur = 54;
        lion->hauteur = 42;

        // Mâle
        if (lion->sexe == MALE)
        {
            lion->droite = textureLion;
            lion->gauche = textureLion;
        }

        // Femelle
        else
        {
            lion->droite = textureLionne;
            lion->gauche = textureLionne;
        }

        lion->tempsReproduction = 0;
    }
}

// ================= RÉGULATION SURPOPULATION LIONS =================

void regulerSurpopulationLions(Simulation *simulation)
{
    // Nombre total de lions encore vivants
    int nombreLions =
    compterLionsVivants(simulation);


    // Si la population devient trop importante
    if(nombreLions > 12)
    {
        // Parcourt tous les clans
        for(int c=0 ; c<simulation->nombreClans ; c++)
        {
            // Parcourt tous les lions du clan
            for(int i=0 ;
                i<simulation->clans[c].nombreLions ;
                i++)
            {
                // Raccourci vers le lion actuel
                Lion *lion =
                &simulation->clans[c].lions[i];


                // Ignore les lions morts
                if(lion->vivant==0)
                {
                    continue;
                }


                // Ignore les lionceaux
                // on évite de tuer les bébés
                if(lion->typeAge==LIONCEAU)
                {
                    continue;
                }


                // Plus la population monte,
                // plus le risque augmente

                // Probabilité faible
                // environ 1 chance sur 600
                if(rand()%250==0)
                {
                    // Mort naturelle
                    lion->vivant=0;

                    // On arrête après un seul décès
                    // pour éviter une hécatombe
                    return;
                }
            }
        }
    }
}

int main(void)
{
    // Initialise le générateur de nombres aléatoires
    // Sans ça, les lions feraient toujours exactement les mêmes mouvements
    srand(time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO) != 0)                                    // initialisation SDL vidéo
    {
        printf("Erreur SDL_Init : %s\n", SDL_GetError());                 // afficher erreur
        return 1;                                                         // arrêt
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))                         // initialisation SDL_image PNG
    {
        printf("Erreur IMG_Init : %s\n", IMG_GetError());                 // erreur
        SDL_Quit();                                                       // fermeture SDL
        return 1;                                                         // arrêt
    }

    if (TTF_Init() != 0)                                                  // initialisation SDL_ttf
    {
        printf("Erreur TTF_Init : %s\n", TTF_GetError());                 // erreur
        IMG_Quit();                                                       // fermeture SDL_image
        SDL_Quit();                                                       // fermeture SDL
        return 1;                                                         // arrêt
    }

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
    {
        printf("Erreur Mix_OpenAudio : %s\n", Mix_GetError());
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(                                // création de la fenêtre
        "Simulation de vie",                                              // titre
        SDL_WINDOWPOS_CENTERED,                                           // position X
        SDL_WINDOWPOS_CENTERED,                                           // position Y
        LARGEUR,                                                          // largeur
        HAUTEUR,                                                          // hauteur
        0                                                                 
    );

    if (window == NULL)                                                   // si erreur
    {
        printf("Erreur fenêtre : %s\n", SDL_GetError());                  // afficher erreur
        TTF_Quit();                                                       // libérer TTF
        IMG_Quit();                                                       // libérer image
        SDL_Quit();                                                       // libérer SDL
        Mix_CloseAudio();
        return 1;                                                         // arrêt
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(                          // création renderer
        window,                                                           // lié à la fenêtre
        -1,                                                               // choix automatique
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC              // GPU + VSync
    );

    if (renderer == NULL)                                                 // si erreur
    {
        printf("Erreur renderer : %s\n", SDL_GetError());                 // afficher erreur
        SDL_DestroyWindow(window);                                        // détruire fenêtre
        Mix_CloseAudio();
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);            // activer transparence

    SDL_Texture *fond = IMG_LoadTexture(renderer, "ressources/Fond_menu_PS2.png"); // charger image fond

    if (fond == NULL)                                                     // si erreur
    {
        printf("Erreur image : %s\n", IMG_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        Mix_CloseAudio();
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Texture *fondSimulation = IMG_LoadTexture(renderer, "ressources/FondSimulation.png");

    if (fondSimulation == NULL)
    {
        printf("Erreur fond simulation : %s\n", IMG_GetError());
    }

    TTF_Font *policeTitre = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 48); // police titre
    TTF_Font *policeBouton = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 32);// police bouton
    TTF_Font *policeDialogue = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 24);
    TTF_Font *policeAide = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 18);
    
    if (policeTitre == NULL || policeBouton == NULL || policeDialogue == NULL || policeAide == NULL)
    {
    printf("Erreur chargement police : %s\n", TTF_GetError());
    SDL_DestroyTexture(fond);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    Mix_CloseAudio();
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return 1;
    }

    Mix_Music *musiqueMenu = Mix_LoadMUS("ressources/Nan_Sira_Madi.mp3");

    if (musiqueMenu == NULL)
    {
        printf("Erreur chargement musique : %s\n", Mix_GetError());
        SDL_DestroyTexture(fond);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        Mix_CloseAudio();
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    Mix_Music *musiqueIntro = Mix_LoadMUS("ressources/This_Land-Hans_Zimmer.mp3");

    if (musiqueIntro == NULL)                                                        // si le chargement échoue
    {
    printf("Erreur chargement musique intro : %s\n", Mix_GetError());            // affiche l'erreur
    Mix_FreeMusic(musiqueMenu);                                                  // libère la musique du menu
    SDL_DestroyTexture(fond);                                                    // libère le fond
    SDL_DestroyRenderer(renderer);                                               // libère le renderer
    SDL_DestroyWindow(window);                                                   // libère la fenêtre
    Mix_CloseAudio();                                                            // ferme l'audio
    TTF_Quit();                                                                  // ferme SDL_ttf
    IMG_Quit();                                                                  // ferme SDL_image
    SDL_Quit();                                                                  // ferme SDL
    return 1;                                                                    // arrête le programme
    }

    // Charge la musique utilisée pendant la simulation
    Mix_Music *musiqueSimulation = Mix_LoadMUS("ressources/Helvegen.mp3");

    // Vérifie si le chargement a échoué
    if (musiqueSimulation == NULL)
    {
        // Affiche l'erreur SDL_mixer
        printf("Erreur chargement musique simulation : %s\n", Mix_GetError());
    }

    Mix_VolumeMusic(128);   // règle le volume de la musique entre 0 et 128

    if (Mix_PlayMusic(musiqueMenu, -1) == -1)   // lance la musique en boucle infinie
    {
        printf("Erreur lecture musique : %s\n", Mix_GetError());   // affiche l'erreur si la lecture échoue
    }

    Mix_Chunk *sonLion = Mix_LoadWAV("ressources/rugissement.wav");   // charge l'effet sonore du rugissement

    if (sonLion == NULL)                                              // si le chargement échoue
    {
        printf("Erreur chargement son lion : %s\n", Mix_GetError());  // affiche l'erreur
        Mix_FreeMusic(musiqueMenu);                                   // libère la musique
        SDL_DestroyTexture(fond);                                     // libère le fond
        SDL_DestroyRenderer(renderer);                                // libère le renderer
        SDL_DestroyWindow(window);                                    // libère la fenêtre
        Mix_CloseAudio();                                             // ferme l'audio
        TTF_Quit();                                                   // ferme SDL_ttf
        IMG_Quit();                                                   // ferme SDL_image
        SDL_Quit();                                                   // ferme SDL
        return 1;                                                     // arrête le programme
    }

    Mix_VolumeChunk(sonLion, 100);   // règle le volume du rugissement 

    Bouton boutons[NOMBRE_BOUTONS];                                     // tableau contenant les boutons du menu

    Bouton boutonRetour;                                                // Bouton permettant de revenir au menu principal

    int luminosite = 0;                                                 // plus la valeur augmente, plus l'écran devient sombre
    int volumeMusique = 128;                                            // SDL_mixer utilise des valeurs entre 0 et 128

    EtatJeu etatJeu = MENU;      // état actuel du programme
    int indiceDialogue = 0;      // index du dialogue courant
    Simulation simulation = initialiserSimulation();         // crée toute la simulation 

    // ================= CHARGEMENT DES TEXTURES DES ANIMAUX =================

    // Charge l'image du lion mâle
    SDL_Texture *textureLion = IMG_LoadTexture(
        renderer,
        "ressources/image_animaux/lion.png"
    );

    // Vérifie si le chargement a échoué
    if (textureLion == NULL)
    {
        printf(
            "Erreur texture lion : %s\n",
            IMG_GetError()
        );
    }

    // Charge l'image de la lionne
    SDL_Texture *textureLionne = IMG_LoadTexture(
        renderer,
        "ressources/image_animaux/lionne.png"
    );

    // Vérifie si le chargement a échoué
    if (textureLionne == NULL)
    {
        printf(
            "Erreur texture lionne : %s\n",
            IMG_GetError()
        );
    }

    SDL_Texture *textureHerbe = IMG_LoadTexture(renderer, "ressources/image_animaux/herbe.png");

    if (textureHerbe == NULL)
    {
        printf("Erreur texture herbe : %s\n", IMG_GetError());
    }

    // Charge l'image de la gazelle mâle
    SDL_Texture *textureGazelleMale = IMG_LoadTexture(
        renderer,
        "ressources/image_animaux/gazelle_male.png"
    );

    // Vérifie si le chargement a échoué
    if (textureGazelleMale == NULL)
    {
        printf("Erreur texture gazelle male : %s\n", IMG_GetError());
    }

    // Charge l'image de la gazelle femelle
    SDL_Texture *textureGazelleFemelle = IMG_LoadTexture(
        renderer,
        "ressources/image_animaux/gazelle_femelle.png"
    );

    // Vérifie si le chargement a échoué
    if (textureGazelleFemelle == NULL)
    {
        printf("Erreur texture gazelle femelle : %s\n", IMG_GetError());
    }

    // Charge l'image du faon
    SDL_Texture *textureFaon = IMG_LoadTexture(
        renderer,
        "ressources/image_animaux/faon.png"
    );

    // Vérifie si le chargement a échoué
    if (textureFaon == NULL)
    {
        printf("Erreur texture faon : %s\n", IMG_GetError());
    }

    // Charge l'image du lionceau
    SDL_Texture *textureLionceau = IMG_LoadTexture(
        renderer,
        "ressources/image_animaux/lionceau.png"
    );

    // Vérifie si le chargement a échoué
    if (textureLionceau == NULL)
    {
        printf(
            "Erreur texture lionceau : %s\n",
            IMG_GetError()
        );
    }

    initialiserHerbes(&simulation, textureHerbe);
    initialiserGazelles(&simulation);

    // Parcourt toutes les gazelles
    for (int i = 0; i < simulation.nombreGazelles; i++)
    {
        // Si c'est un faon
        if (simulation.gazelles[i].typeAge == FAON)
        {
            simulation.gazelles[i].droite = textureFaon;
            simulation.gazelles[i].gauche = textureFaon;
        }

        // Sinon si c'est un mâle adulte
        else if (simulation.gazelles[i].sexe == MALE)
        {
            simulation.gazelles[i].droite = textureGazelleMale;
            simulation.gazelles[i].gauche = textureGazelleMale;
        }

        // Sinon c'est une femelle adulte
        else
        {
            simulation.gazelles[i].droite = textureGazelleFemelle;
            simulation.gazelles[i].gauche = textureGazelleFemelle;
        }
    }


    // ================= ATTRIBUTION DES TEXTURES AUX LIONS =================

    // Parcourt tous les lions du clan 0
    for (int i = 0; i < simulation.clans[0].nombreLions; i++)
    {
        // Si le lion est un mâle
        if (simulation.clans[0].lions[i].sexe == MALE)
        {
            // Image utilisée quand il regarde à droite
            simulation.clans[0].lions[i].droite = textureLion;

            // Même image utilisée pour la gauche
            // (elle sera retournée automatiquement)
            simulation.clans[0].lions[i].gauche = textureLion;
        }

        // Sinon c'est une femelle
        else
        {
            // Image utilisée quand la lionne regarde à droite
            simulation.clans[0].lions[i].droite = textureLionne;

            // Même image utilisée pour la gauche
            simulation.clans[0].lions[i].gauche = textureLionne;
        }
    }

    int largeurBouton = 460;                                          // largeur commune des boutons
    int hauteurBouton = 70;                                           // hauteur commune des boutons
    int espacementBoutons = 30;                                       // espace vertical entre deux boutons

    int hauteurTotaleBoutons = NOMBRE_BOUTONS * hauteurBouton + (NOMBRE_BOUTONS - 1) * espacementBoutons;   // hauteur totale occupée par les 3 boutons + les espacements
    int xBouton = (LARGEUR - largeurBouton) / 2;                      // position X pour centrer horizontalement les boutons
    int yPremierBouton = (HAUTEUR - hauteurTotaleBoutons) / 2 + 80;   // position Y du premier bouton pour centrer verticalement le bloc

    boutons[0].rectangle.x = xBouton;                                 // position X bouton 1
    boutons[0].rectangle.y = yPremierBouton;                          // position Y bouton 1
    boutons[0].rectangle.w = largeurBouton;                           // largeur bouton 1
    boutons[0].rectangle.h = hauteurBouton;                           // hauteur bouton 1
    boutons[0].texte = "LANCER LA SIMULATION";                        // texte bouton 1

    boutons[1].rectangle.x = xBouton;                                 // position X bouton 2
    boutons[1].rectangle.y = yPremierBouton + hauteurBouton + espacementBoutons; // position Y bouton 2
    boutons[1].rectangle.w = largeurBouton;                           // largeur bouton 2
    boutons[1].rectangle.h = hauteurBouton;                           // hauteur bouton 2
    boutons[1].texte = "REGLAGES";                                    // texte bouton 2

    boutons[2].rectangle.x = xBouton;                                 // position X bouton 3
    boutons[2].rectangle.y = yPremierBouton + 2 * (hauteurBouton + espacementBoutons); // position Y bouton 3
    boutons[2].rectangle.w = largeurBouton;                           // largeur bouton 3
    boutons[2].rectangle.h = hauteurBouton;                           // hauteur bouton 3
    boutons[2].texte = "QUITTER";                                     // texte bouton 3                                        // texte bouton 3

    boutonRetour.rectangle.x = 40;
    boutonRetour.rectangle.y = 40;
    boutonRetour.rectangle.w = 220;
    boutonRetour.rectangle.h = 60;
    boutonRetour.texte = "RETOUR";

    DialogueIntro dialogues[] =
    {
        {"Approchez… approchez du feu… car ce que je vais dire vient d’un temps que vos yeux n’ont jamais vu…", "ressources/Sage1.png", NULL},
        {"Il fut un temps… un temps ancien… un temps où l’homme n’était pas encore venu troubler la terre…", "ressources/Sage1.png", NULL},
        {"À cette époque… la savane respirait librement… et chaque être connaissait sa place…", "ressources/Sage1.png", NULL},
        {"Le vent parlait aux arbres… les rivières chantaient sans être retenues… et la terre donnait sans être blessée…", "ressources/Sage1.png", NULL},
        {"Les animaux ne prenaient que ce dont ils avaient besoin… jamais plus… jamais moins…", "ressources/Sage1.png", NULL},
        {"Et au sommet de ce monde… régnait le lion…", "ressources/Lion1.png", NULL},
        {"Le lion n’était pas seulement le plus fort… il était le gardien… le gardien de l’équilibre…", "ressources/DomaineLion.png", NULL},
        {"Il veillait… non pour dominer… mais pour préserver…", "ressources/DomaineLion.png", NULL},
        {"Écoutez maintenant… car je ne parle plus en homme…", "ressources/Sage3.png", NULL},
        {"Je parle avec la voix du lion…", "ressources/Lion1.png", NULL},
        {"Mon fils… regarde cette savane… elle n’est pas à nous… mais nous lui appartenons…", "ressources/DiscussionLionceau.png", NULL},
        {"L’herbe nourrit les troupeaux…", "ressources/cyclevie.png", NULL},
        {"Les troupeaux nourrissent les chasseurs…", "ressources/cyclevie.png", NULL},
        {"Et les chasseurs… retournent à la terre…", "ressources/cyclevie.png", NULL},
        {"Ainsi va le cercle… ainsi va la vie…", "ressources/cyclevie.png", NULL},
        {"N’oublie jamais… nous ne sommes pas des rois… nous sommes des gardiens…", "ressources/DiscussionLionceau.png", NULL},
        {"Si nous prenons trop… la terre se fatigue…", "ressources/DiscussionLionceau.png", NULL},
        {"Si nous détruisons… le cercle se brise…", "ressources/DiscussionLionceau.png", NULL},
        {"De père en fils… nous protégeons cet équilibre…", "ressources/DiscussionLionceau.png", NULL},
        {"Car si la savane meurt… alors nous mourrons avec elle…", "ressources/DiscussionLionceau.png", NULL},
        {"Les herbivores mangent l’herbe…", "ressources/cyclevie.png", NULL},
        {"Les carnivores mangent les herbivores…", "ressources/cyclevie.png", NULL},
        {"Et lorsque les carnivores tombent… leur corps nourrit la terre…", "ressources/cyclevie.png", NULL},
        {"Et de la terre… renaît l’herbe…", "ressources/cyclevie.png", NULL},
        {"Rien ne disparaît… tout revient…", "ressources/cyclevie.png", NULL},
        {"Mais un jour… quelque chose a changé…", "ressources/Sage2.png", NULL},
        {"Un être est arrivé… un être qui ne connaissait pas sa place…", "ressources/Sage1.png", NULL},
        {"L’homme…", "ressources/braconnage.png", NULL},
        {"Il a pris plus qu’il ne fallait…", "ressources/braconnage.png", NULL},
        {"Il a oublié le cercle…", "ressources/braconnage.png", NULL},
        {"Et la savane… a commencé à se taire…", "ressources/braconnage.png", NULL},
        {"Alors je vous pose la question…", "ressources/Sage1.png", NULL},
        {"Serez-vous comme l’homme…", "ressources/Sage4.png", NULL},
        {"Ou comme le lion ?", "ressources/Sage4.png", NULL}
    };

    int nombreDialogues = sizeof(dialogues) / sizeof(dialogues[0]);

    for (int i = 0; i < nombreDialogues; i++)
    {
        dialogues[i].image = chargerImage(renderer, dialogues[i].cheminImage);

        if (dialogues[i].image == NULL)
        {
            printf("Erreur chargement image dialogue %d\n", i);
        }
    }

    int programmeActif = 1;                                              // contrôle boucle
    SDL_Event event;                                                     // variable événement
    int simulationPause = 0;                                             // 1 = simulation en pause 0 = simulation active
    int etapeSuivante = 0;                                               // Permet d'exécuter une seule frame en pause
    int vitesseSimulation = 1;                                           // Vitesse normale = 1 Plus grand = simulation plus rapide
    int afficherHUD = 0;                                                 // 0 = HUD caché, 1 = HUD affiché
    SDL_Rect boutonHUD = {15, 15, 45, 45};                               // bouton ? en haut à gauche


    while (programmeActif)                                               // boucle principale
    {
        int xSouris, ySouris;                                            // position souris
        SDL_GetMouseState(&xSouris, &ySouris);                           // récupérer position

        while (SDL_PollEvent(&event))                                    // lire événements
        {
            if (event.type == SDL_QUIT)                                  // fermer fenêtre
                programmeActif = 0;

            if (etatJeu == INTRO && event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_SPACE && event.key.repeat == 0)
            {
                indiceDialogue++;                                        // passe au dialogue suivant

                // Si tous les dialogues ont été affichés
                if (indiceDialogue >= nombreDialogues)
                {
                    // Arrête les effets sonores en cours
                    Mix_HaltChannel(-1);

                    // Arrête la musique de l'introduction
                    Mix_HaltMusic();

                    // Vérifie que la musique simulation existe
                    if (musiqueSimulation != NULL)
                    {
                        // Lance la musique de simulation
                        // -1 = boucle infinie
                        Mix_PlayMusic( musiqueSimulation, -1);
                    }

                    // Passe à l'état simulation
                    etatJeu = SIMULATION;
                }
            }

            // Si une touche est pressée pendant la simulation
            if (etatJeu == SIMULATION && event.type == SDL_KEYDOWN && event.key.repeat == 0)
            {
                // Récupère la touche physique du clavier
                SDL_Scancode touche = event.key.keysym.scancode;

                // Touche P : active ou désactive la pause
                if (touche == SDL_SCANCODE_P)
                {
                    simulationPause = !simulationPause;

                    printf("Pause : %d\n", simulationPause);
                }

                // Touche N : avance d'une étape si la simulation est en pause
                if (touche == SDL_SCANCODE_N)
                {
                    if (simulationPause == 1)
                    {
                        etapeSuivante = 1;

                        printf("Etape suivante\n");
                    }
                }

                // Touche + du pavé numérique OU touche =
                if (touche == SDL_SCANCODE_KP_PLUS || touche == SDL_SCANCODE_EQUALS)
                {
                    vitesseSimulation++;

                    if (vitesseSimulation > 10)
                    {
                        vitesseSimulation = 10;
                    }

                    printf("Vitesse simulation : %d\n", vitesseSimulation);
                }

                // Touche - du pavé numérique OU touche - physique
                if (touche == SDL_SCANCODE_KP_MINUS || touche == SDL_SCANCODE_6)
                {
                    vitesseSimulation--;

                    if (vitesseSimulation < 1)
                    {
                        vitesseSimulation = 1;
                    }

                    printf("Vitesse simulation : %d\n", vitesseSimulation);
                }
            }
            // Si on clique dans la simulation
            if (etatJeu == SIMULATION && event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT)
            {
                // Si on clique sur le bouton ?
                if (sourisDansRectangle(xSouris, ySouris, boutonHUD))
                {
                    // Affiche ou cache le HUD
                    afficherHUD = !afficherHUD;
                }
            } 
            if (etatJeu == MENU && event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) // clic gauche
            {
                for (int i = 0; i < NOMBRE_BOUTONS; i++)                 // parcourir boutons
                {
                    if (sourisDansRectangle(xSouris, ySouris, boutons[i].rectangle))   // si on clique dans un bouton
                    {
                        
                        Mix_PlayChannel(-1, sonLion, 0);                               // joue le rugissement une seule fois

                        if (i == 0)                                                    // bouton "Lancer la simulation"
                        {
                            Mix_HaltMusic();         // arrête la musique du menu
                            if (Mix_PlayMusic(musiqueIntro, 0) == -1)                                 // lance la musique de l'intro une seule fois
                            {
                                printf("Erreur lecture musique intro : %s\n", Mix_GetError());        // affiche l'erreur si la lecture échoue
                            }
                            etatJeu = INTRO;                                    // passe à l’introduction
                            indiceDialogue = 0;                                                        // commence au premier dialogue
                        }
                        if (i == 1)                                                    // bouton "Réglages"
                        {
                            etatJeu = REGLAGES;                                      // test actuel
                        }

                        if (i == 2)                                                    // bouton "Quitter"
                        {
                            SDL_Delay(1200);                                           // laisse le temps au rugissement de se jouer
                            programmeActif = 0;                                        // ferme le programme
                        }
                    }
                }
            }
            // Si on est dans l'écran des réglages et qu'une touche est pressée
            if (etatJeu == REGLAGES && event.type == SDL_KEYDOWN)
            {
                // Flèche droite : augmente la luminosité
                if (event.key.keysym.sym == SDLK_RIGHT)
                {
                    // On diminue le filtre noir
                    luminosite = luminosite - 10;

                    // Empêche la luminosité de dépasser le maximum
                    if (luminosite < 0)
                    {
                        luminosite = 0;
                    }
                }

                // Flèche gauche : diminue la luminosité
                if (event.key.keysym.sym == SDLK_LEFT)
                {
                    // On augmente le filtre noir
                    luminosite = luminosite + 10;

                    // Limite l'assombrissement
                    if (luminosite > 180)
                    {
                        luminosite = 180;
                    }
                }

                // Flèche haut : augmente le volume
                if (event.key.keysym.sym == SDLK_UP)
                {
                    // Augmente le volume
                    volumeMusique = volumeMusique + 8;

                    // Limite SDL_mixer : maximum 128
                    if (volumeMusique > 128)
                    {
                        volumeMusique = 128;
                    }

                    // Applique le volume
                    Mix_VolumeMusic(volumeMusique);
                    Mix_VolumeChunk(sonLion, volumeMusique);
                }

                // Flèche bas : diminue le volume
                if (event.key.keysym.sym == SDLK_DOWN)
                {
                    // Diminue le volume
                    volumeMusique = volumeMusique - 8;

                    // Empêche le volume d'être négatif
                    if (volumeMusique < 0)
                    {
                        volumeMusique = 0;
                    }

                    // Applique le volume
                    Mix_VolumeMusic(volumeMusique);
                    Mix_VolumeChunk(sonLion, volumeMusique);
                }
            }

            // Si on est dans les réglages et qu'on clique avec la souris
            if (etatJeu == REGLAGES &&
                event.type == SDL_MOUSEBUTTONDOWN &&
                event.button.button == SDL_BUTTON_LEFT)
            {
                // Si le clic est dans le bouton retour
                if (sourisDansRectangle(xSouris, ySouris, boutonRetour.rectangle))
                {
                    // Retour au menu principal
                    etatJeu = MENU;
                }
            }      
        }
        if (etatJeu == MENU)                                                    // si on est dans le menu principal
        {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);                     // couleur utilisée pour effacer l'écran
            SDL_RenderClear(renderer);                                          // efface l'écran

            SDL_Rect dest = {0, 0, LARGEUR, HAUTEUR};                           // rectangle plein écran
            SDL_RenderCopy(renderer, fond, NULL, &dest);                        // affiche l'image de fond du menu

            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 110);                     // noir semi-transparent pour la bande du titre

            int largeurBandeTitre = 900;                                        // largeur de la bande derrière le titre
            int hauteurBandeTitre = 90;                                         // hauteur de la bande derrière le titre

            SDL_Rect bande = {                                                  // rectangle de la bande du titre
                (LARGEUR - largeurBandeTitre) / 2,                              // centre horizontalement la bande
                40,                                                             // position verticale de la bande
                largeurBandeTitre,                                              // largeur de la bande
                hauteurBandeTitre                                               // hauteur de la bande
            };

            SDL_RenderFillRect(renderer, &bande);                               // dessine la bande sombre

            SDL_Color couleurTitre = {230, 200, 120, 255};                      // couleur dorée du titre

            int wTitre = 0;                                                     // largeur du texte du titre
            int hTitre = 0;                                                     // hauteur du texte du titre

            SDL_Texture *titre = creerTextureTexte(                             // crée la texture du titre
                renderer,                                                       // renderer utilisé pour créer la texture
                policeTitre,                                                    // police du titre
                "SIMULATION DE VIE",                                            // texte du titre
                couleurTitre,                                                   // couleur du titre
                &wTitre,                                                        // récupération de la largeur
                &hTitre                                                         // récupération de la hauteur
            );

            if (titre != NULL)                                                  // si la texture du titre a bien été créée
            {
                SDL_Rect rectTitre = {                                          // rectangle de destination du titre
                    (LARGEUR - wTitre) / 2,                                     // centre horizontalement le titre
                    bande.y + (bande.h - hTitre) / 2,                           // centre verticalement le titre dans la bande
                    wTitre,                                                     // largeur du titre
                    hTitre                                                      // hauteur du titre
                };

                SDL_RenderCopy(renderer, titre, NULL, &rectTitre);              // affiche le titre
                SDL_DestroyTexture(titre);                                      // libère la texture du titre
            }

            for (int i = 0; i < NOMBRE_BOUTONS; i++)                            // boucle sur tous les boutons du menu
            {
                int hover = sourisDansRectangle(xSouris, ySouris, boutons[i].rectangle); // vérifie si la souris survole le bouton

                if (hover)                                                      // si la souris est sur le bouton
                    SDL_SetRenderDrawColor(renderer, 30, 20, 10, 230);          // couleur plus opaque pour le survol
                else                                                            // sinon
                    SDL_SetRenderDrawColor(renderer, 30, 20, 10, 150);          // couleur plus transparente pour le bouton normal

                SDL_RenderFillRect(renderer, &boutons[i].rectangle);            // remplit le rectangle du bouton

                SDL_SetRenderDrawColor(renderer, 200, 170, 100, 255);           // couleur du contour
                SDL_RenderDrawRect(renderer, &boutons[i].rectangle);            // dessine le contour du bouton

                SDL_Color couleurTexte = hover ?                                // choisit la couleur du texte selon le survol
                    (SDL_Color){255, 220, 140, 255} :                           // couleur du texte si survol
                    (SDL_Color){230, 210, 180, 255};                            // couleur du texte normale

                int w = 0;                                                      // largeur du texte du bouton
                int h = 0;                                                      // hauteur du texte du bouton

                SDL_Texture *txt = creerTextureTexte(                           // crée la texture du texte du bouton
                    renderer,                                                   // renderer
                    policeBouton,                                               // police des boutons
                    boutons[i].texte,                                           // texte du bouton
                    couleurTexte,                                               // couleur choisie
                    &w,                                                         // récupération largeur
                    &h                                                          // récupération hauteur
                );

                if (txt != NULL)                                                // si la texture du texte existe
                {
                    SDL_Rect rect = {                                           // rectangle d'affichage du texte du bouton
                        boutons[i].rectangle.x + (boutons[i].rectangle.w - w) / 2, // centrage horizontal dans le bouton
                        boutons[i].rectangle.y + (boutons[i].rectangle.h - h) / 2, // centrage vertical dans le bouton
                        w,                                                      // largeur du texte
                        h                                                       // hauteur du texte
                    };

                    SDL_RenderCopy(renderer, txt, NULL, &rect);                 // affiche le texte du bouton
                    SDL_DestroyTexture(txt);                                    // libère la texture du texte
                }
            }

            SDL_RenderPresent(renderer);                                        // affiche tout ce qui a été dessiné à l'écran
        }
        else if (etatJeu == REGLAGES)
        {
            // Efface l'écran en noir
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);

            // Affiche le même fond que le menu
            SDL_Rect dest = {0, 0, LARGEUR, HAUTEUR};
            SDL_RenderCopy(renderer, fond, NULL, &dest);

            // Applique un filtre noir transparent pour gérer la luminosité
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, luminosite);
            SDL_Rect filtreLuminosite = {0, 0, LARGEUR, HAUTEUR};
            SDL_RenderFillRect(renderer, &filtreLuminosite);

            // Définit la couleur du panneau central
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 170);

            // Crée le panneau central des réglages
            SDL_Rect panneau = {
                240,
                120,
                LARGEUR - 480,
                HAUTEUR - 240
            };

            // Affiche le panneau central
            SDL_RenderFillRect(renderer, &panneau);

            // Dessine le contour doré du panneau
            SDL_SetRenderDrawColor(renderer, 200, 170, 100, 255);
            SDL_RenderDrawRect(renderer, &panneau);

            // Couleur du titre
            SDL_Color couleurTitre = {230, 200, 120, 255};

            int wTitreReglages = 0;
            int hTitreReglages = 0;

            // Crée la texture du titre "REGLAGES"
            SDL_Texture *titreReglages = creerTextureTexte(
                renderer,
                policeTitre,
                "REGLAGES",
                couleurTitre,
                &wTitreReglages,
                &hTitreReglages
            );

            // Si la texture du titre existe, on l'affiche
            if (titreReglages != NULL)
            {
                SDL_Rect rectTitreReglages = {
                    (LARGEUR - wTitreReglages) / 2,
                    150,
                    wTitreReglages,
                    hTitreReglages
                };

                SDL_RenderCopy(renderer, titreReglages, NULL, &rectTitreReglages);

                // Libère la texture du titre
                SDL_DestroyTexture(titreReglages);
            }

            // Couleur du texte des options
            SDL_Color couleurTexte = {230, 210, 180, 255};

            // Textes affichés pour les valeurs
            char texteVolume[100];
            char texteLuminosite[100];

            // Prépare le texte du volume
            sprintf(texteVolume, "Volume : %d / 128     Fleche HAUT / BAS", volumeMusique);

            // Prépare le texte de luminosité
            sprintf(texteLuminosite, "Luminosite : %d / 180     Fleche GAUCHE / DROITE", 180 - luminosite);

            int wTexte = 0;
            int hTexte = 0;

            // Crée la texture du texte du volume
            SDL_Texture *textureVolume = creerTextureTexte(
                renderer,
                policeDialogue,
                texteVolume,
                couleurTexte,
                &wTexte,
                &hTexte
            );

            // Affiche le texte du volume
            if (textureVolume != NULL)
            {
                SDL_Rect rectVolume = {330, 280, wTexte, hTexte};
                SDL_RenderCopy(renderer, textureVolume, NULL, &rectVolume);
                SDL_DestroyTexture(textureVolume);
            }

            // Crée la texture du texte de luminosité
            SDL_Texture *textureLuminosite = creerTextureTexte(
                renderer,
                policeDialogue,
                texteLuminosite,
                couleurTexte,
                &wTexte,
                &hTexte
            );

            // Affiche le texte de luminosité
            if (textureLuminosite != NULL)
            {
                SDL_Rect rectLuminosite = {330, 340, wTexte, hTexte};
                SDL_RenderCopy(renderer, textureLuminosite, NULL, &rectLuminosite);
                SDL_DestroyTexture(textureLuminosite);
            }

            // Vérifie si la souris survole le bouton retour
            int hoverRetour = sourisDansRectangle(xSouris, ySouris, boutonRetour.rectangle);

            // Couleur du bouton retour selon le survol
            if (hoverRetour)
            {
                SDL_SetRenderDrawColor(renderer, 30, 20, 10, 230);
            }
            else
            {
                SDL_SetRenderDrawColor(renderer, 30, 20, 10, 150);
            }

            // Dessine le bouton retour
            SDL_RenderFillRect(renderer, &boutonRetour.rectangle);

            // Dessine le contour du bouton retour
            SDL_SetRenderDrawColor(renderer, 200, 170, 100, 255);
            SDL_RenderDrawRect(renderer, &boutonRetour.rectangle);

            SDL_Color couleurRetour;

            // Choisit la couleur du texte retour selon le survol
            if (hoverRetour)
            {
                couleurRetour = (SDL_Color){255, 220, 140, 255};
            }
            else
            {
                couleurRetour = (SDL_Color){230, 210, 180, 255};
            }

            int wRetour = 0;
            int hRetour = 0;

            // Crée la texture du texte "RETOUR"
            SDL_Texture *texteRetour = creerTextureTexte(
                renderer,
                policeBouton,
                boutonRetour.texte,
                couleurRetour,
                &wRetour,
                &hRetour
            );

            // Affiche le texte du bouton retour
            if (texteRetour != NULL)
            {
                SDL_Rect rectRetour = {
                    boutonRetour.rectangle.x + (boutonRetour.rectangle.w - wRetour) / 2,
                    boutonRetour.rectangle.y + (boutonRetour.rectangle.h - hRetour) / 2,
                    wRetour,
                    hRetour
                };

                SDL_RenderCopy(renderer, texteRetour, NULL, &rectRetour);
                SDL_DestroyTexture(texteRetour);
            }

            // Affiche tout ce qui a été dessiné
            SDL_RenderPresent(renderer);
        }
        else if (etatJeu == INTRO)                                              // si on est dans l'introduction narrative
        {
            if (indiceDialogue >= nombreDialogues)                              // sécurité si l'indice dépasse le tableau
            {
                Mix_HaltChannel(-1);                                            // arrête les effets sonores en cours
                Mix_HaltMusic();                                                // arrête la musique de l'intro
                etatJeu = SIMULATION;                                           // on passe à la simulation
            }
            
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);                     // couleur utilisée pour effacer l'écran
            SDL_RenderClear(renderer);                                          // efface l'écran

            if (dialogues[indiceDialogue].image != NULL)                        // si l'image du dialogue courant existe
            {
                int largeurImage = 0;                                           // largeur réelle de l'image
                int hauteurImage = 0;                                           // hauteur réelle de l'image

                SDL_QueryTexture(                                               // récupère les dimensions de la texture
                    dialogues[indiceDialogue].image,                            // texture à interroger
                    NULL,                                                       // format non nécessaire ici
                    NULL,                                                       // accès non nécessaire ici
                    &largeurImage,                                              // stocke la largeur réelle
                    &hauteurImage                                               // stocke la hauteur réelle
                );

                // Conversion en float pour éviter la division entière
                // Sans (float), largeurImage / hauteurImage donnerait un entier tronqué
                float ratioImage = (float)largeurImage / hauteurImage;          // ratio largeur/hauteur de l'image
                float ratioEcran = (float)LARGEUR / HAUTEUR;                    // ratio largeur/hauteur de la fenêtre

                int newW = 0;                                                   // largeur finale d'affichage de l'image
                int newH = 0;                                                   // hauteur finale d'affichage de l'image

                if (ratioImage > ratioEcran)                                    // si l'image est relativement plus large que l'écran
                {
                    newW = LARGEUR;                                             // on prend toute la largeur de la fenêtre
                    newH = (int)(LARGEUR / ratioImage);                         // on calcule la hauteur en gardant les proportions
                }
                else                                                            // si l'image est relativement plus haute que l'écran
                {
                    newH = HAUTEUR;                                             // on prend toute la hauteur de la fenêtre
                    newW = (int)(HAUTEUR * ratioImage);                         // on calcule la largeur en gardant les proportions
                }

                SDL_Rect destinationImage = {                                   // rectangle final d'affichage de l'image
                    (LARGEUR - newW) / 2,                                       // centre horizontalement l'image
                    (HAUTEUR - newH) / 2,                                       // centre verticalement l'image
                    newW,                                                       // largeur calculée
                    newH                                                        // hauteur calculée
                };

                SDL_RenderCopy(renderer, dialogues[indiceDialogue].image, NULL, &destinationImage); // affiche l'image sans déformation
            }

            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);                     // couleur noire semi-transparente pour la boîte de dialogue
            SDL_Rect boiteDialogue = {70, HAUTEUR - 190, LARGEUR - 140, 110};   // rectangle de la boîte de dialogue
            SDL_RenderFillRect(renderer, &boiteDialogue);                       // remplit la boîte de dialogue

            SDL_SetRenderDrawColor(renderer, 200, 170, 100, 255);               // couleur du contour de la boîte
            SDL_RenderDrawRect(renderer, &boiteDialogue);                       // dessine le contour de la boîte

            SDL_Color couleurDialogue = {255, 240, 210, 255};                   // couleur du texte de dialogue

            int largeurDialogue = 0;                                            // largeur du texte du dialogue
            int hauteurDialogue = 0;                                            // hauteur du texte du dialogue

            SDL_Texture *textureDialogue = creerTextureTexteWrap(               // crée la texture du dialogue avec retour à la ligne automatique
                renderer,                                                       // renderer
                policeDialogue,                                                 // police du dialogue
                dialogues[indiceDialogue].texte,                                // texte du dialogue courant
                couleurDialogue,                                                // couleur du texte
                LARGEUR - 200,                                                  // largeur maximale autorisée avant retour à la ligne
                &largeurDialogue,                                               // récupération largeur réelle
                &hauteurDialogue                                                // récupération hauteur réelle
            );

            if (textureDialogue != NULL)                                        // si la texture du dialogue a été créée
            {
                SDL_Rect rectDialogue = {                                       // rectangle d'affichage du texte du dialogue
                    95,                                                         // marge gauche
                    HAUTEUR - 170,                                              // position verticale dans la boîte
                    largeurDialogue,                                            // largeur du dialogue
                    hauteurDialogue                                             // hauteur du dialogue
                };

                SDL_RenderCopy(renderer, textureDialogue, NULL, &rectDialogue); // affiche le dialogue
                SDL_DestroyTexture(textureDialogue);                            // libère la texture du dialogue
            }

            SDL_Color couleurAide = {220, 220, 220, 255};                       // couleur du texte d'aide joueur

            int largeurAide = 0;                                                // largeur du texte d'aide
            int hauteurAide = 0;                                                // hauteur du texte d'aide

            SDL_Texture *textureAide = creerTextureTexte(                       // crée la texture du texte d'aide
                renderer,                                                       // renderer
                policeAide,                                                     // police d'aide
                "Appuie sur ESPACE pour continuer",                             // message affiché au joueur
                couleurAide,                                                    // couleur du message
                &largeurAide,                                                   // récupération largeur
                &hauteurAide                                                    // récupération hauteur
            );

            if (textureAide != NULL)                                            // si la texture d'aide a été créée
            {
                SDL_Rect rectAide = {                                           // rectangle d'affichage du texte d'aide
                    LARGEUR - largeurAide - 90,                                 // alignement vers la droite
                    HAUTEUR - 45,                                               // position en bas
                    largeurAide,                                                // largeur du texte
                    hauteurAide                                                 // hauteur du texte
                };

                SDL_RenderCopy(renderer, textureAide, NULL, &rectAide);         // affiche l'aide
                SDL_DestroyTexture(textureAide);                                // libère la texture d'aide
            }

            SDL_RenderPresent(renderer);                                        // affiche tout à l'écran
        }
        else if (etatJeu == SIMULATION)                                         // si on est dans l'état simulation
        {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);

            // Affichage du fond de la simulation
            if (fondSimulation != NULL)
            {
                SDL_Rect rectFondSimulation = {0, 0, LARGEUR, HAUTEUR};
                SDL_RenderCopy(renderer, fondSimulation, NULL, &rectFondSimulation);
            }
            
            // Parcourt toutes les herbes présentes dans la simulation
            for (int i = 0; i < simulation.nombreHerbes; i++)
            {
                // Met à jour l'état de l'herbe
                mettreAJourHerbe(&simulation.herbes[i]);

                // Affiche l'herbe
                afficherHerbe(renderer, simulation.herbes[i]);
            }

            // ================= GAZELLES =================

            for (int i = 0; i < simulation.nombreGazelles; i++)
            {
                // Met à jour seulement si
                // pas en pause OU étape suivante demandée
                if (!simulationPause || etapeSuivante)
                {
                    // Répète plusieurs fois selon la vitesse
                    for (int v = 0; v < vitesseSimulation; v++)
                    {
                        int enDanger = gazelleFuitLions(&simulation.gazelles[i],&simulation);

                        if (enDanger == 0)
                        {
                            gazelleChercheHerbe(&simulation.gazelles[i], simulation.herbes, simulation.nombreHerbes);
                        }
                        mettreAJourGazelle(&simulation.gazelles[i]);
                        gererFaimGazelle(&simulation.gazelles[i]);
                        gererReposGazelle(&simulation.gazelles[i]);
                        faireVieillirGazelle(&simulation.gazelles[i], textureGazelleMale, textureGazelleFemelle);
                        gazelleMangeHerbe(&simulation.gazelles[i], simulation.herbes, simulation.nombreHerbes);
                    }

                }        

                // Affiche la gazelle
                afficherGazelle(renderer, simulation.gazelles[i]);
            }

            // ================= LIONS =================

            // Parcourt tous les lions du clan 0
            for (int i = 0; i < simulation.clans[0].nombreLions; i++)
            {
                if (!simulationPause || etapeSuivante)
                {
                    for (int v = 0; v < vitesseSimulation; v++)
                    {
                        lionChasseGazelle(&simulation.clans[0].lions[i], simulation.gazelles, simulation.nombreGazelles);
                        mettreAJourLion(&simulation.clans[0].lions[i]);
                        gererFaimLion(&simulation.clans[0].lions[i]);
                        gererReposLion(&simulation.clans[0].lions[i]);
                        faireVieillirLion(&simulation.clans[0].lions[i], textureLion, textureLionne);
                        lionMangeGazelle(&simulation.clans[0].lions[i], simulation.gazelles, simulation.nombreGazelles);
                    }
                }

                afficherLion(renderer, simulation.clans[0].lions[i]);
            }

            // Régulation automatique de la population évite une population bloquée à 20
            regulerSurpopulationLions(&simulation);

            // ================= REPRODUCTION =================

            // Si la simulation n'est pas en pause
            // ou qu'on avance étape par étape
            if (!simulationPause || etapeSuivante)
            {
                // Tente une reproduction des gazelles
                reproduireGazelles(&simulation);
                reproduireLions(&simulation, textureLionceau);
            }

            etapeSuivante = 0;                                                    // Une seule frame exécutée :
            // ================= BOUTON HUD =================

            // Choisit la couleur du fond du bouton HUD
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 170);

            // Dessine le fond du bouton HUD
            SDL_RenderFillRect(renderer, &boutonHUD);

            // Choisit la couleur dorée du contour
            SDL_SetRenderDrawColor(renderer, 200, 170, 100, 255);

            // Dessine le contour du bouton HUD
            SDL_RenderDrawRect(renderer, &boutonHUD);

            // Couleur du texte du bouton
            SDL_Color couleurBoutonHUD = {255, 220, 140, 255};

            // Largeur du texte du bouton
            int wBoutonHUD = 0;

            // Hauteur du texte du bouton
            int hBoutonHUD = 0;

            // Crée la texture du texte "?"
            SDL_Texture *texteBoutonHUD = creerTextureTexte(
                renderer,
                policeBouton,
                "?",
                couleurBoutonHUD,
                &wBoutonHUD,
                &hBoutonHUD
            );

            // Si le texte a bien été créé
            if (texteBoutonHUD != NULL)
            {
                // Rectangle pour centrer le "?" dans le bouton
                SDL_Rect rectTexteBoutonHUD = {
                    boutonHUD.x + (boutonHUD.w - wBoutonHUD) / 2,
                    boutonHUD.y + (boutonHUD.h - hBoutonHUD) / 2,
                    wBoutonHUD,
                    hBoutonHUD
                };

                // Affiche le "?"
                SDL_RenderCopy(renderer, texteBoutonHUD, NULL, &rectTexteBoutonHUD);

                // Libère la texture du texte
                SDL_DestroyTexture(texteBoutonHUD);
            }

            // Si le HUD est ouvert
            if (afficherHUD)
            {
                // Tableau qui contient les espèces affichées dans le HUD
                EspeceHUD especes[3];

                // Première espèce : les lions
                especes[0].nom = "Lions";

                // On compte automatiquement les lions vivants
                especes[0].nombreVivants = compterLionsVivants(&simulation);

                // Deuxième espèce : les gazelles
                especes[1].nom = "Gazelles";

                // On compte automatiquement les gazelles vivantes
                especes[1].nombreVivants = compterGazellesVivantes(&simulation);

                // Troisième espèce : les herbes
                especes[2].nom = "Herbes";

                // On compte automatiquement les herbes disponibles
                especes[2].nombreVivants = compterHerbesDisponibles(&simulation);

                // On trie les espèces du plus grand nombre vers le plus petit
                trierEspecesParNombreDecroissant(especes, 3);

                // Rectangle du panneau HUD
                SDL_Rect panneauHUD = {15, 70, 360, 360};

                // Fond noir transparent du panneau
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 170);
                SDL_RenderFillRect(renderer, &panneauHUD);

                // Contour doré du panneau
                SDL_SetRenderDrawColor(renderer, 200, 170, 100, 255);
                SDL_RenderDrawRect(renderer, &panneauHUD);

                // Couleur du texte du HUD
                SDL_Color couleurTexteHUD = {255, 255, 255, 255};

                // Tableau contenant toutes les lignes du HUD
                char lignesHUD[12][100];

                // Prépare les lignes de commandes
                sprintf(lignesHUD[0], "COMMANDES");
                sprintf(lignesHUD[1], "P : Pause / Reprendre");
                sprintf(lignesHUD[2], "N : Etape suivante");
                sprintf(lignesHUD[3], "+ : Accelerer");
                sprintf(lignesHUD[4], "- : Ralentir");

                // Prépare les informations d'état
                sprintf(lignesHUD[5], "Vitesse : %d", vitesseSimulation);
                sprintf(lignesHUD[6], "Etat : %s", simulationPause ? "PAUSE" : "EN COURS");

                // Ligne vide pour séparer les sections
                sprintf(lignesHUD[7], " ");

                // Titre de la liste des espèces
                sprintf(lignesHUD[8], "ESPECES VIVANTES");

                // Affiche les espèces triées
                sprintf(lignesHUD[9], "%s : %d", especes[0].nom, especes[0].nombreVivants);
                sprintf(lignesHUD[10], "%s : %d", especes[1].nom, especes[1].nombreVivants);
                sprintf(lignesHUD[11], "%s : %d", especes[2].nom, especes[2].nombreVivants);

                // Affiche chaque ligne du HUD
                for (int i = 0; i < 12; i++)
                {
                    // Largeur du texte
                    int w = 0;

                    // Hauteur du texte
                    int h = 0;

                    // Crée une texture pour la ligne actuelle
                    SDL_Texture *texteHUD = creerTextureTexte(
                        renderer,
                        policeAide,
                        lignesHUD[i],
                        couleurTexteHUD,
                        &w,
                        &h
                    );

                    // Si la texture existe
                    if (texteHUD != NULL)
                    {
                        // Position de la ligne dans le panneau
                        SDL_Rect rectTexteHUD = {
                            panneauHUD.x + 20,
                            panneauHUD.y + 20 + i * 26,
                            w,
                            h
                        };

                        // Affiche la ligne
                        SDL_RenderCopy(renderer, texteHUD, NULL, &rectTexteHUD);

                        // Libère la texture de la ligne
                        SDL_DestroyTexture(texteHUD);
                    }
                }
            }
            // Affiche la liste triée des espèces vivantes

            SDL_RenderPresent(renderer);                                  // affiche tout à l'écran
        }
    }

    for (int i = 0; i < nombreDialogues; i++)
    {
        if (dialogues[i].image != NULL)
        {
            SDL_DestroyTexture(dialogues[i].image);   // libère l'image de chaque dialogue
        }
    }
    

    TTF_CloseFont(policeTitre);                                         // libérer police
    TTF_CloseFont(policeBouton);                                        // libère police bouton
    TTF_CloseFont(policeDialogue);                                      // libère la police des dialogues
    TTF_CloseFont(policeAide);                                          // libère la police du texte d'aide
    SDL_DestroyTexture(textureLion);                                    // Libère la texture du lion mâle
    SDL_DestroyTexture(textureLionne);                                  // Libère la texture de la lionne
    SDL_DestroyTexture(textureGazelleMale);
    SDL_DestroyTexture(textureGazelleFemelle);
    SDL_DestroyTexture(textureFaon);
    SDL_DestroyTexture(textureHerbe);
    SDL_DestroyTexture(fondSimulation);
    SDL_DestroyTexture(fond);                                           // libérer image
    SDL_DestroyRenderer(renderer);                                      // libérer renderer
    SDL_DestroyWindow(window);                                          // libérer fenêtre
    Mix_FreeChunk(sonLion);                                             // libère l'effet sonore
    Mix_FreeMusic(musiqueMenu);                                         // libère musique menu
    Mix_FreeMusic(musiqueIntro);                                        // libère musique intro
    Mix_FreeMusic(musiqueSimulation); 
    Mix_CloseAudio();                                                   // fermer Mix_OpenAudio
    TTF_Quit();                                                         // fermer SDL_ttf
    IMG_Quit();                                                         // fermer SDL_image
    SDL_Quit();                                                         // fermer SDL

    return 0;                                                           // fin programme
}

