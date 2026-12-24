#include "apli.h"
#include "media_manager.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <optional>
#include <vector>

using namespace std;


int apli::lireEntier(const string& message) const {
    int valeur;
    while (true) {
        cout << message;
        if (cin >> valeur) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valeur;
        }
        if (cin.eof() || cin.bad()) {
            exit(0); // Évite la boucle infinie si le terminal est fermé
        }
        cout << "Erreur : veuillez entrer un nombre entier valide.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double apli::lireDouble(const string& message) const {
    double valeur;
    while (true) {
        cout << message;
        if (cin >> valeur) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valeur;
        }
        if (cin.eof() || cin.bad()) {
            exit(0);
        }
        cout << "Erreur : veuillez entrer un nombre valide.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void apli::afficherMenuPrincipal() const {
    cout << "\n========================================\n"
         << "             MANGA MANAGER              \n"
         << "========================================\n"
         << "1. Afficher tous les mangas\n"
         << "2. Rechercher / Filtrer un manga\n"
         << "3. Top 5\n"
         << "4. Trier les mangas\n"
         << "5. Consulter les details\n"
         << "6. Ajouter / modifier / supprimer\n"
         << "9. Parametres\n"
         << "0. Quitter\n";
}

void apli::afficherSousMenuRecherche() const {
    cout << "\n--- SOUS-MENU : RECHERCHER / FILTRER ---\n"
         << "1. Rechercher par titre (insensible a la casse)\n"
         << "2. Rechercher par identifiant (ID)\n"
         << "3. Filtrer par score minimal\n"
         << "4. Rechercher un personnage (global)\n"
         << "0. Retour au menu principal\n";
}

void apli::afficherSousMenuTri() const {
    cout << "\n--- SOUS-MENU : TRIER ---\n"
         << "1. Trier par identifiant (ID)\n"
         << "2. Trier par score\n"
         << "3. Trier par nombre de chapitres\n"
         << "4. Trier par titre\n"
         << "0. Retour au menu principal\n";
}

void apli::afficherSousMenuGestion() const {
    cout << "\n--- SOUS-MENU : GESTION ---\n"
         << "1. Ajouter un manga\n"
         << "2. Modifier un manga\n"
         << "3. Supprimer un manga (par ID)\n"
         << "0. Retour au menu principal\n";
}


void apli::traiterRecherche() {
    int choix;
    do {
        afficherSousMenuRecherche();
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            string titreRecherche;
            cout << "Titre ou mot-cle recherche : ";
            getline(cin, titreRecherche);

            vector<manga> resultats = biblio.rechercherParTitreInsensible(titreRecherche);
            if (!resultats.empty()) {
                cout << "---------------------------------\n";
                for (const auto& m : resultats) {
                    m.afficherInformations();
                }
            } else {
                cout << "---------------------------------\n";
                cout << "Aucun manga trouve.\n";
            }
        } 
        else if (choix == 2) {
            int id = lireEntier("ID recherche : ");
            const manga* m = biblio.rechercherParId(id);
            if (m != nullptr) {
                cout << "---------------------------------\n";
                m->afficherInformations();
            } else {
                cout << "---------------------------------\n";
                cout << "ID introuvable.\n";
            }
        } 
        else if (choix == 3) {
        double scoreMin = lireDouble("Score minimal (0 pour ignorer) : ");
        string genre;
        cout << "Genre (ex: Seinen, Action, Sport - laisser vide pour tous) : ";
        getline(cin, genre);

        vector<manga> filtres = biblio.filtrer(scoreMin, genre);
        if (!filtres.empty()) {
        cout << "\n" << left
             << setw(8) << "ID"
             << setw(33) << "Titre"
             << setw(15) << "Genre"
             << setw(10) << "Chap."
             << "Score\n"
             << string(74, '-') << "\n";

        for (const auto& m : filtres) {
            m.afficherInformations();
        }
        cout << "\nTotal : " << filtres.size() << " mangas trouves.\n";
    } else {
        cout << "---------------------------------\n";
        cout << "Aucun manga ne correspond a ces criteres.\n";
    }
}
    else if (choix == 4) {
    string nomPerso;
    cout << "Nom du personnage recherche : ";
    getline(cin, nomPerso);

    auto resultats = biblio.rechercherPersonnageGlobal(nomPerso);
    if (resultats.empty()) {
        cout << "---------------------------------\n";
        cout << "Aucun personnage trouve.\n";
    } else {
        for (const auto& paire : resultats) {
            cout << "\n[Manga : " << paire.first << "]";
            paire.second.afficherFicheDetaillee();
        }
    }
}

        else if (choix != 0) {
            cout << "Option invalide.\n";
        }
    } while (choix != 0);
}

void apli::traiterTri() {
    int choix;
    do {
        afficherSousMenuTri();
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            biblio.trierParId();
            cout << "Liste triee par identifiant :\n";
            biblio.afficherTout();
        } else if (choix == 2) {
            biblio.trierParScore();
            cout << "Liste triee par score :\n";
            biblio.afficherTout();
        } else if (choix == 3) {
            biblio.trierParChapitres();
            cout << "Liste triee par chapitres (inconnus a la fin) :\n";
            biblio.afficherTout();
        } else if (choix == 4) {
            biblio.trierParTitre();
            cout << "Liste triee par titre :\n";
            biblio.afficherTout();
        } else if (choix != 0) {
            cout << "Option invalide.\n";
        }
    } while (choix != 0);
}

void apli::traiterDetails() {
    string titreRecherche;
    cout << "\nTitre du manga a consulter : ";
    getline(cin, titreRecherche);

    vector<manga> resultats = biblio.rechercherParTitreInsensible(titreRecherche);
    if (resultats.empty()) {
        cout << "Manga introuvable.\n";
        return;
    }

    // Récupère le vrai objet dans la bibliothèque pour sauvegarder les réglages audio
    manga* m = biblio.rechercherParId(resultats[0].getId());
    if (m == nullptr) return;

    m->afficherDetailsComplet();

    int choixMedia = -1;
    while (choixMedia != 0) {
        cout << "\n--- CONSULTATION MULTIMEDIA ---\n"
             << "1. Afficher la couverture (Fenetre Windows Qt)\n"
             << "2. Lire la bande-annonce (YouTube)\n"
             << "3. Gerer la piste audio (Lecture / Pause / Volume)\n"
             << "4. Consulter la fiche detaillee d'un personnage\n"
             << "0. Revenir a Manga Manager\n";
        choixMedia = lireEntier("Votre choix : ");

        if (choixMedia == 1) {
            MediaManager::afficherCouverture(m->getMedia().cover, m->getTitre());
        } else if (choixMedia == 2) {
            MediaManager::lireBandeAnnonce(m->getMedia().trailer);
        } else if (choixMedia == 3) {
            MediaManager::gererAudioPiste(m->getMediaModifiable().audio, m->getTitre());
        } else if (choixMedia == 4) {
            if (m->getPersonnages().empty()) {
                cout << "Aucun personnage renseigne pour ce manga.\n";
            } else {
                int idPerso = lireEntier("ID du personnage a consulter : ");
                bool trouve = false;
                for (const auto& p : m->getPersonnages()) {
                    if (p.getId() == idPerso) {
                        p.afficherFicheDetaillee();
                        if (!p.getImage().empty()) {
                            MediaManager::afficherCouverture(p.getImage(), p.getNom());
                        }
                        trouve = true;
                        break;
                    }
                }
                if (!trouve) {
                    cout << "Personnage introuvable avec cet ID dans ce manga.\n";
                }
            }
        } else if (choixMedia != 0) {
            cout << "Option invalide.\n";
        }
    }
}



void apli::traiterGestion() {
    int choix;
    do {
        afficherSousMenuGestion();
        choix = lireEntier("Votre choix : ");

        if (choix == 1) { // Ajouter
            int id = lireEntier("ID : ");
            string titre;
            cout << "Titre : ";
            getline(cin, titre);

            string genreInput;
            cout << "Genre principal (ex: Action, Seinen, Shonen) : ";
            getline(cin, genreInput);
            vector<string> genres = { genreInput.empty() ? "Inconnu" : genreInput };

            string auteur;
            cout << "Auteur (laisser vide si inconnu) : ";
            getline(cin, auteur);

            string statut;
            cout << "Statut (ex: Publishing, Finished - laisser vide si inconnu) : ";
            getline(cin, statut);

            string synopsis;
            cout << "Synopsis (laisser vide si aucun) : ";
            getline(cin, synopsis);

            int chapInput = lireEntier("Chapitres (-1 si inconnu) : ");
            optional<int> chap = (chapInput < 0) ? nullopt : optional<int>(chapInput);
            double score = lireDouble("Score : ");

            manga nouveau(id, titre, genres, chap, score);
            if (!auteur.empty()) nouveau.setAuteur(auteur);
            if (!statut.empty()) nouveau.setStatut(statut);
            if (!synopsis.empty()) nouveau.setSynopsis(synopsis);
            Media med;
cout << "Chemin de la couverture (ex: assets/images/nom.jpg - laisser vide si aucun) : ";
getline(cin, med.cover);

cout << "Lien YouTube de la bande-annonce (laisser vide si aucun) : ";
getline(cin, med.trailer);

nouveau.setMedia(med);

            biblio.ajoutermanga(nouveau);
            cout << "Manga ajoute avec succes.\n";
        } 
        else if (choix == 2) { // Modifier
            int idRecherche = lireEntier("ID du manga a modifier : ");
            const manga* m = biblio.rechercherParId(idRecherche);
            if (m != nullptr) {
                cout << "Manga actuel :\n";
                m->afficherDetailsComplet();
                
                biblio.supprimermanga(idRecherche);
                
                cout << "Entrez les nouvelles informations :\n";
                int nouvelId = lireEntier("Nouvel ID : ");
                string titre;
                cout << "Nouveau titre : ";
                getline(cin, titre);

                string genreInput;
                cout << "Nouveau genre principal : ";
                getline(cin, genreInput);
                vector<string> genres = { genreInput.empty() ? "Inconnu" : genreInput };

                string auteur;
                cout << "Nouvel auteur (laisser vide si inconnu) : ";
                getline(cin, auteur);

                string statut;
                cout << "Nouveau statut (laisser vide si inconnu) : ";
                getline(cin, statut);

                string synopsis;
                cout << "Nouveau synopsis (laisser vide si aucun) : ";
                getline(cin, synopsis);

                int chapInput = lireEntier("Nouveaux chapitres (-1 si inconnu) : ");
                optional<int> chap = (chapInput < 0) ? nullopt : optional<int>(chapInput);
                double score = lireDouble("Nouveau score : ");

                manga modifie(nouvelId, titre, genres, chap, score);
                if (!auteur.empty()) modifie.setAuteur(auteur);
                if (!statut.empty()) modifie.setStatut(statut);
                if (!synopsis.empty()) modifie.setSynopsis(synopsis);
                Media med;
cout << "Chemin de la couverture (ex: assets/images/nom.jpg - laisser vide si aucun) : ";
getline(cin, med.cover);

cout << "Lien YouTube de la bande-annonce (laisser vide si aucun) : ";
getline(cin, med.trailer);

modifie.setMedia(med);
                biblio.ajoutermanga(modifie);
                cout << "Manga modifie avec succes.\n";
            } else {
                cout << "ID introuvable.\n";
            }
        } 
        else if (choix == 3) { // Supprimer
            int id = lireEntier("ID a supprimer : ");
            if (biblio.supprimermanga(id)) {
                cout << "Manga supprime.\n";
            } else {
                cout << "ID introuvable.\n";
            }
        } 
        else if (choix != 0) {
            cout << "Option invalide.\n";
        }
    } while (choix != 0);
}



void apli::afficherSousMenuParametres() const {
    cout << "\n--- SOUS-MENU : PARAMETRES ---\n"
         << "1. Recharger le fichier JSON (" << fichierSource << ")\n"
         << "2. Regler le volume global (actuel : " << MediaManager::getVolumeGlobal() << "%)\n"
         << "0. Retour au menu principal\n";
}

void apli::traiterParametres() {
    int choix;
    do {
        afficherSousMenuParametres();
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            if (biblio.chargerJSON(fichierSource)) {
                cout << "Fichier recharge avec succes.\n";
            }
        } else if (choix == 2) {
            int nouveauVolume = lireEntier("Nouveau volume global (0-100) : ");
            MediaManager::setVolumeGlobal(nouveauVolume);
        } else if (choix != 0) {
            cout << "Option invalide.\n";
        }
    } while (choix != 0);
}


void apli::executer() {
    biblio.chargerJSON(fichierSource);
    int choix = -1;

    while (choix != 0) {
        afficherMenuPrincipal();
        choix = lireEntier("Votre choix : ");

        switch (choix) {
            case 1:
                biblio.afficherTout();
                break;
            case 2:
                traiterRecherche();
                break;
            case 3:
                biblio.afficherTop5();
                break;
            case 4:
                traiterTri();
                break;
            case 5:
                traiterDetails();
                break;
            case 6:
                traiterGestion();
                break;
            case 9:
                traiterParametres();
                break;
            case 0:
                cout << "---------------------------------\n";
                cout << "Au revoir !\n";
                break;
            default:
                cout << "Choix invalide. Veuillez reessayer.\n";
                break;
        }
    }
}
