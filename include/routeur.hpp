#ifndef ROUTEUR_HPP
#define ROUTEUR_HPP

#include "personne.hpp"
#include <string>

class Routeur : public Personne {
private:
    std::string principalesCourses;

public:
    Routeur(const std::string& nom, const std::string& prenom,
            const std::string& adresse, const std::string& telephone,
            const std::string& principalesCourses);

    std::string getPrincipalesCourses() const;
    void afficher() const override;
};

#endif