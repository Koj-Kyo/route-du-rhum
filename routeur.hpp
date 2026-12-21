#ifndef ROUTEUR_HPP
#define ROUTEUR_HPP

#include "Personne.hpp"
#include <string>

class Bateau; // forward declaration pour eviter une inclusion circulaire avec Bateau.hpp

class Routeur : public Personne {
private:
    std::string principalesCourses;
    int nbBateauxRoutes;

public:
    Routeur(const std::string& nom, const std::string& prenom,
            const std::string& adresse, const std::string& telephone,
            const std::string& principalesCourses);

    std::string getPrincipalesCourses() const;
    int getNbBateauxRoutes() const;

    bool peutRouter() const;
    void incrementerBateauxRoutes();
    void afficher() const override;
};

#endif