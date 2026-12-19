#include "library/Bibliotheque.h"

#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>

// Constructeur
Bibliotheque::Bibliotheque() : tete(nullptr) {
}

// Destructeur
Bibliotheque::~Bibliotheque() {

    Noeud* courant = tete;

    while (courant != nullptr) {
        Noeud* suivant = courant->getSuivant();
        delete courant;
        courant = suivant;
    }

    tete = nullptr;
}

// Ajouter une image
bool Bibliotheque::ajouterImage(const DescripteurImage& descripteur) {

    if (!descripteur.estValide()) {
        return false;
    }

    // Vérifier l'unicité du numéro
    if (rechercherImage(descripteur.getNumero()) != nullptr) {
        return false;
    }

    Noeud* nouveau = new Noeud(descripteur);

    // Insertion en tête de liste
    nouveau->definirSuivant(tete);
    tete = nouveau;

    return true;
}

// Rechercher une image par son numéro
Noeud* Bibliotheque::rechercherImage(int numero) const {

    Noeud* courant = tete;

    while (courant != nullptr) {

        if (courant->getDescripteur().getNumero() == numero) {
            return courant;
        }

        courant = courant->getSuivant();
    }

    return nullptr;
}

// Supprimer une image
bool Bibliotheque::supprimerImage(int numero) {

    Noeud* courant = tete;
    Noeud* precedent = nullptr;

    while (courant != nullptr) {

        if (courant->getDescripteur().getNumero() == numero) {

            if (precedent == nullptr) {
                tete = courant->getSuivant();
            } else {
                precedent->definirSuivant(courant->getSuivant());
            }

            delete courant;
            return true;
        }

        precedent = courant;
        courant = courant->getSuivant();
    }

    return false;
}

// Modifier les informations d'une image
bool Bibliotheque::modifierImage(
    int numero,
    const std::string& nouveauTitre,
    double nouveauCout,
    char nouvelAcces,
    const std::string& nouvelleCaracteristique
) {

    Noeud* noeud = rechercherImage(numero);

    if (noeud == nullptr) {
        return false;
    }

    DescripteurImage candidat = noeud->getDescripteur();

    candidat.modifier(
        nouveauTitre,
        nouveauCout,
        nouvelAcces,
        nouvelleCaracteristique
    );

    if (!candidat.estValide()) {
        return false;
    }

    noeud->getDescripteur() = candidat;

    return true;
}

// Trier par coût décroissant
void Bibliotheque::trierParCout() {

    if (tete == nullptr) {
        return;
    }

    bool echange;

    do {
        echange = false;

        Noeud* courant = tete;

        while (courant->getSuivant() != nullptr) {

            Noeud* suivant = courant->getSuivant();

            if (courant->getDescripteur().getCout() <
                suivant->getDescripteur().getCout()) {

                std::swap(
                    courant->getDescripteur(),
                    suivant->getDescripteur()
                );

                echange = true;
            }

            courant = suivant;
        }

    } while (echange);
}

// Filtrer les images par coût
std::vector<DescripteurImage> Bibliotheque::filtrerParCout(
    double minimum,
    double maximum
) const {

    std::vector<DescripteurImage> resultats;

    if (minimum > maximum) {
        return resultats;
    }

    Noeud* courant = tete;

    while (courant != nullptr) {

        double cout = courant->getDescripteur().getCout();

        if (cout >= minimum && cout <= maximum) {
            resultats.push_back(courant->getDescripteur());
        }

        courant = courant->getSuivant();
    }

    return resultats;
}

// Retourner le nombre d'images
int Bibliotheque::nombreImages() const {

    int compteur = 0;
    Noeud* courant = tete;

    while (courant != nullptr) {
        compteur++;
        courant = courant->getSuivant();
    }

    return compteur;
}

// Sauvegarder la bibliothèque
bool Bibliotheque::sauvegarder(
    const std::string& nomFichier
) const {

    std::ofstream fichier(nomFichier);

    if (!fichier.is_open()) {
        return false;
    }

    Noeud* courant = tete;

    while (courant != nullptr) {

        const DescripteurImage& d = courant->getDescripteur();

        fichier << d.getSource() << ";"
                << d.getTitre() << ";"
                << d.getNumero() << ";"
                << d.getCout() << ";"
                << d.getAcces() << ";"
                << d.getCaracteristique() << ";"
                << d.getCheminImage() << "\n";

        courant = courant->getSuivant();
    }

    return fichier.good();
}

// Charger une bibliothèque
bool Bibliotheque::charger(
    const std::string& nomFichier
) {

    std::ifstream fichier(nomFichier);

    if (!fichier.is_open()) {
        return false;
    }

    // Utiliser une bibliothèque temporaire
    Bibliotheque temporaire;

    std::string ligne;

    while (std::getline(fichier, ligne)) {

        if (ligne.empty()) {
            continue;
        }

        std::stringstream ss(ligne);

        std::string source;
        std::string titre;
        std::string numeroTexte;
        std::string coutTexte;
        std::string accesTexte;
        std::string caracteristique;
        std::string cheminImage;

        if (!std::getline(ss, source, ';') ||
            !std::getline(ss, titre, ';') ||
            !std::getline(ss, numeroTexte, ';') ||
            !std::getline(ss, coutTexte, ';') ||
            !std::getline(ss, accesTexte, ';') ||
            !std::getline(ss, caracteristique, ';')) {

            return false;
        }

        // Chemin facultatif pour les anciens fichiers
        if (!std::getline(ss, cheminImage)) {
            cheminImage = "";
        }

        try {

            int numero = std::stoi(numeroTexte);
            double cout = std::stod(coutTexte);

            if (accesTexte.size() != 1) {
                return false;
            }

            DescripteurImage d(
                source,
                titre,
                numero,
                cout,
                accesTexte[0],
                caracteristique,
                cheminImage
            );

            if (!temporaire.ajouterImage(d)) {
                return false;
            }

        } catch (...) {
            return false;
        }
    }

    if (fichier.bad()) {
        return false;
    }

    // Libérer l'ancienne bibliothèque
    Noeud* courant = tete;

    while (courant != nullptr) {

        Noeud* suivant = courant->getSuivant();

        delete courant;

        courant = suivant;
    }

    // Transférer les nouveaux éléments
    tete = temporaire.tete;
    temporaire.tete = nullptr;

    return true;
}

// Consulter uniquement les images autorisées
std::vector<DescripteurImage> Bibliotheque::consulterImages(
    const Utilisateur& utilisateur
) const {

    std::vector<DescripteurImage> resultats;

    Noeud* courant = tete;

    while (courant != nullptr) {

        const DescripteurImage& d = courant->getDescripteur();

        if (utilisateur.peutConsulterImage(d.getAcces())) {
            resultats.push_back(d);
        }

        courant = courant->getSuivant();
    }

    return resultats;
}