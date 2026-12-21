#ifndef BATEAU_HPP
#define BATEAU_HPP
#include "Categorie.hpp"
#include "Skipper.hpp"
#include "Routeur.hpp"
#include "Sponsor.hpp"
#include <string>
#include <vector>

class Bateau {
private:
    std::string nom;
    float longueur;
    float largeur;
    bool abandon;
    float tempsTraverse;

    Categorie* categorie;
    Skipper* skipper;
    std::vector<Routeur*> routeurs;
    std::vector<Sponsor*> sponsors;

public:
    Bateau(const std::string& nom, float longueur, float largeur,
           bool abandon, float tempsTraverse,
           Categorie* categorie, Skipper* skipper);

    std::string getNom() const;
    float getLongueur() const;
    float getLargeur() const;
    bool estAbandonne() const;
    float getTempsTraverse() const;
    Categorie* getCategorie() const;
    Skipper* getSkipper() const;
    const std::vector<Sponsor*>& getSponsors() const;

    bool ajouterRouteur(Routeur* r);
    void ajouterSponsor(Sponsor* s);
    void afficher() const;
};

#endif