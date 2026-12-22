#include <iostream>
#include "course.hpp"
#include <memory>

int main(int argc, char *argv[])
{
   Course course("Route du Rhum", 2026);

    // Les bornes suivantes servent uniquement a cet exemple.
    Categorie* imoca = course.ajouterCategorie(
        std::make_unique<Categorie>("IMOCA", "mono", 18000, 18500));
    Categorie* class40 = course.ajouterCategorie(
        std::make_unique<Categorie>("Class40", "mono", 12000, 12500));

    Skipper* alice = course.ajouterSkipper(
        std::make_unique<Skipper>("Martin", "Alice", "Saint-Malo", "0101",
                                  35, "Navigatrice", "Aucun"));
    Skipper* luc = course.ajouterSkipper(
        std::make_unique<Skipper>("Durand", "Luc", "Brest", "0202",
                                  40, "Navigateur", "Aucun"));
    Skipper* lea = course.ajouterSkipper(
        std::make_unique<Skipper>("Petit", "Lea", "Lorient", "0303",
                                  32, "Navigatrice", "Aucun"));

    Routeur* routeur = course.ajouterRouteur(
        std::make_unique<Routeur>("Robert", "Alex", "Rennes", "0404",
                                  "Courses transatlantiques"));

    Sponsor* sponsor = course.ajouterSponsor(
        std::make_unique<Sponsor>("Ocean", "0505", "Nantes", "Camille"));
    Sponsor* autreSponsor = course.ajouterSponsor(
        std::make_unique<Sponsor>("Voile", "0606", "Brest", "Sam"));

    if (!imoca || !class40 || !alice || !luc || !lea ||
        !routeur || !sponsor || !autreSponsor) {
        std::cerr << "Erreur lors de la creation des donnees.\n";
        return 1;
    }

    alice->ajouterPalmares(Palmares("Course exemple", 2024, 2));

    auto bateau1 = std::make_unique<Bateau>("Alize", 18280, 5500, imoca, alice);
    auto bateau2 = std::make_unique<Bateau>("Vent", 18280, 5400, imoca, luc);
    auto bateau3 = std::make_unique<Bateau>("Vague", 12190, 4500, class40, lea);

    if (!bateau1->ajouterRouteur(routeur) ||
        !bateau1->ajouterSponsor(sponsor) ||
        !bateau2->ajouterRouteur(routeur) ||
        !bateau2->ajouterSponsor(sponsor) ||
        !bateau3->ajouterRouteur(routeur) ||
        !bateau3->ajouterSponsor(autreSponsor)) {
        std::cerr << "Erreur lors de la preparation des bateaux.\n";
        return 1;
    }

    Bateau* alize = course.ajouterBateau(bateau1);
    Bateau* vent = course.ajouterBateau(bateau2);
    Bateau* vague = course.ajouterBateau(bateau3);

    if (!alize || !vent || !vague) {
        std::cerr << "Erreur lors de l'inscription d'un bateau.\n";
        return 1;
    }

    if (!alize->enregistrerArrivee(1000000) ||
        !vent->enregistrerArrivee(1000000) ||
        !vague->enregistrerAbandon()) {
        std::cerr << "Erreur lors de la saisie des resultats.\n";
        return 1;
    }

    auto absolu = course.calculerClassementAbsolu();
    auto classementImoca = course.calculerClassementCategorie(imoca);
    auto classementClass40 = course.calculerClassementCategorie(class40);

    if (!absolu || !classementImoca || !classementClass40) {
        std::cerr << "Resultats incomplets.\n";
        return 1;
    }

    std::cout << "\nClassement absolu\n";
    course.afficherClassement(*absolu);

    std::cout << "\nClassement IMOCA\n";
    course.afficherClassement(*classementImoca);

    std::cout << "\nClassement Class40\n";
    course.afficherClassement(*classementClass40);

    std::cout << "\nVainqueurs par categorie\n";
    course.afficherVainqueursCategories();

    std::cout << "\nMeilleurs sponsors\n";
    course.afficherMeilleursSponsors();

    return 0;
}
