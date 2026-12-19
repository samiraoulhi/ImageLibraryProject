#ifndef UTILISATEUR_H
#define UTILISATEUR_H

#include <string>

/**
 * @enum NiveauAcces
 * @brief Définit les différents niveaux d'accès des utilisateurs.
 */
enum class NiveauAcces {
    INCONNU,  ///< Utilisateur non authentifié ou inconnu.
    NIVEAU_1, ///< Accès limité à la consultation des images libres.
    NIVEAU_2  ///< Accès complet à la bibliothèque.
};

/**
 * @class Utilisateur
 * @brief Représente un utilisateur de l'application.
 *
 * Cette classe permet d'identifier un utilisateur à partir de son code
 * et de vérifier ses droits d'accès aux fonctionnalités et aux images.
 */
class Utilisateur {
private:
    std::string code;      ///< Code unique d'identification.
    NiveauAcces niveau;    ///< Niveau d'accès de l'utilisateur.

public:
    /**
     * @brief Constructeur par défaut.
     * Initialise un utilisateur inconnu.
     */
    Utilisateur();

    /**
     * @brief Constructeur avec paramètres.
     * @param code Code d'identification de l'utilisateur.
     * @param niveau Niveau d'accès attribué à l'utilisateur.
     */
    Utilisateur(const std::string& code, NiveauAcces niveau);

    /**
     * @brief Vérifie le format du code utilisateur.
     * @param code Code à vérifier.
     * @return true si le format est valide, false sinon.
     */
    static bool verifierFormatCode(const std::string& code);

    /**
     * @brief Identifie l'utilisateur à partir d'un code saisi.
     * @param codeSaisi Code fourni par l'utilisateur.
     * @return true si l'identification réussit, false sinon.
     */
    bool identifier(const std::string& codeSaisi);

    /**
     * @brief Vérifie les droits de l'utilisateur sur une action.
     * @param action Nom de l'action demandée.
     * @return true si l'utilisateur possède les droits nécessaires.
     */
    bool verifierDroits(const std::string& action) const;

    /**
     * @brief Vérifie si l'utilisateur peut consulter une image.
     * @param accesImage Droit d'accès de l'image (L ou R).
     * @return true si l'accès est autorisé, false sinon.
     */
    bool peutConsulterImage(char accesImage) const;

    /**
     * @brief Retourne le code de l'utilisateur.
     * @return Code d'identification.
     */
    std::string getCode() const;

    /**
     * @brief Retourne le niveau d'accès de l'utilisateur.
     * @return Niveau d'accès actuel.
     */
    NiveauAcces getNiveau() const;

    /**
     * @brief Modifie le niveau d'accès de l'utilisateur.
     * @param nouveauNiveau Nouveau niveau d'accès.
     */
    void definirNiveau(NiveauAcces nouveauNiveau);
};

#endif