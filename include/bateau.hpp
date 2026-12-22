#ifndef BATEAU_HPP
#define BATEAU_HPP

#include "categorie.hpp"
#include "skipper.hpp"
#include "routeur.hpp"
#include "sponsor.hpp"
#include <cstdint>
#include <string>
#include <vector>

enum class EtatBateau {
    EN_ATTENTE,
    ARRIVE,
    ABANDONNE
};

class Course;

class Bateau {
private:
    std::string nom;
    int longueurMm;
    int largeurMm;
    EtatBateau etat;
    std::int64_t tempsSecondes;

    Categorie* categorie;
    Skipper* skipper;
    std::vector<Routeur*> routeurs;
    std::vector<Sponsor*> sponsors;
    bool inscrit;

    void verrouillerAssociations();
    friend class Course;

public:
    Bateau(const std::string& nom, int longueurMm, int largeurMm,
           Categorie* categorie, Skipper* skipper);

    Bateau(const Bateau&) = delete;
    Bateau& operator=(const Bateau&) = delete;

    std::string getNom() const;
    int getLongueurMm() const;
    int getLargeurMm() const;
    EtatBateau getEtat() const;
    std::int64_t getTempsSecondes() const;

    Categorie* getCategorie() const;
    Skipper* getSkipper() const;
    const std::vector<Routeur*>& getRouteurs() const;
    const std::vector<Sponsor*>& getSponsors() const;

    bool ajouterRouteur(Routeur* routeur);
    bool ajouterSponsor(Sponsor* sponsor);
    bool estComplet() const;

    bool enregistrerArrivee(std::int64_t secondes);
    bool enregistrerAbandon();

    void afficher() const;
};

#endif