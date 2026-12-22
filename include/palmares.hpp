#ifndef PALMARES_HPP
#define PALMARES_HPP

#include <string>

class Palmares {
private:
    std::string nomCourse;
    int annee;
    int classement;

public:
    Palmares(const std::string& nomCourse, int annee, int classement);

    std::string getNomCourse() const;
    int getAnnee() const;
    int getClassement() const;

    void afficher() const;
};

#endif