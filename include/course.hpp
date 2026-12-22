#ifndef COURSE_HPP
#define COURSE_HPP

#include "bateau.hpp"
#include "categorie.hpp"
#include "personne.hpp"
#include "routeur.hpp"
#include "skipper.hpp"
#include "sponsor.hpp"

#include <memory>
#include <optional>
#include <string>
#include <vector>

using Classement = std::vector<const Bateau*>;

class Course {
private:
    std::string nom;
    int annee;

    std::vector<std::unique_ptr<Categorie>> categories;
    std::vector<std::unique_ptr<Personne>> personnes;
    std::vector<std::unique_ptr<Sponsor>> sponsors;
    std::vector<std::unique_ptr<Bateau>> bateaux;

public:
    Course(const std::string& nom, int annee);

    Categorie* ajouterCategorie(std::unique_ptr<Categorie> categorie);
    Skipper* ajouterSkipper(std::unique_ptr<Skipper> skipper);
    Routeur* ajouterRouteur(std::unique_ptr<Routeur> routeur);
    Sponsor* ajouterSponsor(std::unique_ptr<Sponsor> sponsor);

    Bateau* ajouterBateau(std::unique_ptr<Bateau>& bateau);

    std::optional<Classement> calculerClassementAbsolu() const;
    std::optional<Classement> calculerClassementCategorie(
        const Categorie* categorie) const;

    void afficherClassement(const Classement& classement) const;
    void afficherVainqueursCategories() const;
    void afficherMeilleursSponsors() const;
};

#endif