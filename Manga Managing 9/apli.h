#ifndef APLI_H
#define APLI_H

#include "bibli.h"
#include <string>

class apli {
private:
    bibli biblio;
    string fichierSource = "mangas.json";

    
    int lireEntier(const string& message) const;
    double lireDouble(const string& message) const;

   
    void afficherMenuPrincipal() const;
    void afficherSousMenuRecherche() const;
    void afficherSousMenuTri() const;
    void afficherSousMenuGestion() const;
    void afficherSousMenuParametres() const;

    
    void traiterRecherche();
    void traiterTri();
    void traiterDetails();
    void traiterGestion();
    void traiterParametres();

public:
    void executer();
};

#endif
