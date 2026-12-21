#ifndef PALMARES_HPP
#define PALMARES_HPP

#include <string>
using namespace std;
class Palmares{
private:
    string nomCourse;
    int annee;
    int classement;

public:
    Palmares(const string& nomCourse, int annee, int classement);

    string getNomCourse() const;
    int getAnnee() const;
    int getClassement() const;

    void afficher() const;
};

#endif