#ifndef GESTION_UTILISATEURS_H
#define GESTION_UTILISATEURS_H

#include "Utilisateur.h"
#include <vector>
#include <string>

/**
 * @class GestionUtilisateurs
 * @brief Gère les utilisateurs de l'application.
 *
 * Cette classe permet de charger, ajouter, rechercher et authentifier
 * les utilisateurs à partir de leurs codes d'identification.
 */
class GestionUtilisateurs {
private:
    std::vector<Utilisateur> utilisateurs; ///< Liste des utilisateurs enregistrés.

public:
    /**
     * @brief Charge les utilisateurs depuis un fichier.
     * @param nomFichier Chemin du fichier contenant les utilisateurs.
     * @return true si le chargement réussit, false sinon.
     */
    bool chargerUtilisateurs(const std::string& nomFichier);

    /**
     * @brief Ajoute un nouvel utilisateur.
     * @param utilisateur Utilisateur à ajouter.
     * @return true si l'ajout réussit, false sinon.
     */
    bool ajouterUtilisateur(const Utilisateur& utilisateur);

    /**
     * @brief Recherche un utilisateur à partir de son code.
     * @param code Code d'identification recherché.
     * @return Pointeur vers l'utilisateur trouvé, ou nullptr si absent.
     */
    Utilisateur* rechercherUtilisateur(const std::string& code);

    /**
     * @brief Authentifie un utilisateur à partir de son code.
     * @param code Code d'identification saisi.
     * @return Pointeur vers l'utilisateur authentifié, ou nullptr si absent.
     */
    Utilisateur* authentifier(const std::string& code);

    /**
     * @brief Retourne le nombre d'utilisateurs enregistrés.
     * @return Nombre total d'utilisateurs.
     */
    int nombreUtilisateurs() const;
};

#endif