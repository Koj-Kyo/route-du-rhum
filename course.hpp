#ifndef COURSE_HPP
#define COURSE_HPP

#include "Bateau.hpp"
#include "Categorie.hpp"
#include "Personne.hpp"
#include "Sponsor.hpp"
#include <string>
#include <vector>

class Course {
private:
    std::string nom;
    int annee;
    std::vector<Bateau> bateaux;
    std::vector<Categorie> categories;
    std::vector<Personne*> personnes;
    std::vector<Sponsor> sponsors;

public:
    Course(const std::string& nom, int annee);
    ~Course();

    void ajouterBateau(const Bateau& b);
    void ajouterCategorie(const Categorie& c);
    void ajouterPersonne(Personne* p);
    void ajouterSponsor(const Sponsor& s);

    void afficherClassementAbsolu() const;
    void afficherClassementCategorie(const std::string& nomCategorie) const;
    void afficherTousClassements() const;
    void afficherVainqueursCategories() const;
    void afficherMeilleursSponsors() const;
};

#endif