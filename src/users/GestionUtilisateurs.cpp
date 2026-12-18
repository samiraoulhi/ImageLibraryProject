#include "users/GestionUtilisateurs.h"

#include <fstream>
#include <sstream>

// Charger les utilisateurs depuis un fichier
bool GestionUtilisateurs::chargerUtilisateurs(
    const std::string& nomFichier) {

    std::ifstream fichier(nomFichier);

    if (!fichier.is_open()) {
        return false;
    }

    utilisateurs.clear();
    std::string ligne;

    while (std::getline(fichier, ligne)) {

        if (ligne.empty()) {
            continue;
        }

        std::stringstream ss(ligne);
        std::string code;
        std::string niveauTexte;

        if (!std::getline(ss, code, ';') ||
            !std::getline(ss, niveauTexte, ';')) {
            utilisateurs.clear();
            return false;
        }

        NiveauAcces niveau;

        if (niveauTexte == "1") {
            niveau = NiveauAcces::NIVEAU_1;
        }
        else if (niveauTexte == "2") {
            niveau = NiveauAcces::NIVEAU_2;
        }
        else {
            utilisateurs.clear();
            return false;
        }

        Utilisateur utilisateur(code, niveau);

        if (!ajouterUtilisateur(utilisateur)) {
            utilisateurs.clear();
            return false;
        }
    }

    return !fichier.bad();
}

// Ajouter un utilisateur
bool GestionUtilisateurs::ajouterUtilisateur(
    const Utilisateur& utilisateur) {

    if (!Utilisateur::verifierFormatCode(utilisateur.getCode())) {
        return false;
    }

    if (utilisateur.getNiveau() == NiveauAcces::INCONNU) {
        return false;
    }

    if (rechercherUtilisateur(utilisateur.getCode()) != nullptr) {
        return false;
    }

    utilisateurs.push_back(utilisateur);
    return true;
}

// Rechercher un utilisateur
Utilisateur* GestionUtilisateurs::rechercherUtilisateur(
    const std::string& code) {

    for (auto& utilisateur : utilisateurs) {
        if (utilisateur.getCode() == code) {
            return &utilisateur;
        }
    }

    return nullptr;
}

// Authentifier un utilisateur
Utilisateur* GestionUtilisateurs::authentifier(
    const std::string& code) {

    if (!Utilisateur::verifierFormatCode(code)) {
        return nullptr;
    }

    return rechercherUtilisateur(code);
}

// Nombre d'utilisateurs
int GestionUtilisateurs::nombreUtilisateurs() const {
    return static_cast<int>(utilisateurs.size());
}