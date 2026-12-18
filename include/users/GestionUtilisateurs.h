#ifndef GESTION_UTILISATEURS_H
#define GESTION_UTILISATEURS_H

#include "Utilisateur.h"
#include <vector>
#include <string>

class GestionUtilisateurs {
private:
    std::vector<Utilisateur> utilisateurs;

public:
    // Charger les utilisateurs depuis un fichier
    bool chargerUtilisateurs(const std::string& nomFichier);

    // Ajouter un utilisateur
    bool ajouterUtilisateur(const Utilisateur& utilisateur);

    // Rechercher un utilisateur par son code
    Utilisateur* rechercherUtilisateur(const std::string& code);

    // Authentifier un utilisateur
    Utilisateur* authentifier(const std::string& code);

    // Retourner le nombre d'utilisateurs
    int nombreUtilisateurs() const;
};

#endif