#ifndef DESCRIPTEUR_IMAGE_H
#define DESCRIPTEUR_IMAGE_H

#include <string>

/**
 * @class DescripteurImage
 * @brief Représente les métadonnées associées à une image.
 *
 * Contient les informations descriptives d'une image :
 * source, titre, numéro, coût, droits d'accès, caractéristique
 * et chemin du fichier image.
 */
class DescripteurImage {

private:
    std::string source;              ///< Source de l'image.
    std::string titre;               ///< Titre de l'image.
    int numero;                      ///< Numéro unique de l'image.
    double cout;                     ///< Coût de l'image.
    char acces;                      ///< Droit d'accès : L (libre) ou R (restreint).
    std::string caracteristique;     ///< Caractéristique descriptive.
    std::string cheminImage;         ///< Chemin du fichier image.

public:

    /**
     * @brief Constructeur par défaut.
     * Initialise un descripteur avec des valeurs par défaut.
     */
    DescripteurImage();

    /**
     * @brief Constructeur classique.
     * @param source Source de l'image.
     * @param titre Titre de l'image.
     * @param numero Numéro unique de l'image.
     * @param cout Coût de l'image.
     * @param acces Droit d'accès (L ou R).
     * @param caracteristique Caractéristique descriptive.
     */
    DescripteurImage(
        const std::string& source,
        const std::string& titre,
        int numero,
        double cout,
        char acces,
        const std::string& caracteristique
    );

    /**
     * @brief Constructeur avec chemin du fichier image.
     * @param source Source de l'image.
     * @param titre Titre de l'image.
     * @param numero Numéro unique de l'image.
     * @param cout Coût de l'image.
     * @param acces Droit d'accès (L ou R).
     * @param caracteristique Caractéristique descriptive.
     * @param cheminImage Chemin du fichier image sur le disque.
     */
    DescripteurImage(
        const std::string& source,
        const std::string& titre,
        int numero,
        double cout,
        char acces,
        const std::string& caracteristique,
        const std::string& cheminImage
    );

    /**
     * @brief Retourne la source de l'image.
     * @return Source de l'image.
     */
    std::string getSource() const;

    /**
     * @brief Retourne le titre de l'image.
     * @return Titre de l'image.
     */
    std::string getTitre() const;

    /**
     * @brief Retourne le numéro de l'image.
     * @return Numéro unique de l'image.
     */
    int getNumero() const;

    /**
     * @brief Retourne le coût de l'image.
     * @return Coût de l'image.
     */
    double getCout() const;

    /**
     * @brief Retourne le droit d'accès de l'image.
     * @return 'L' pour libre ou 'R' pour restreint.
     */
    char getAcces() const;

    /**
     * @brief Retourne la caractéristique de l'image.
     * @return Caractéristique descriptive.
     */
    std::string getCaracteristique() const;

    /**
     * @brief Retourne le chemin du fichier image.
     * @return Chemin du fichier image.
     */
    std::string getCheminImage() const;

    /**
     * @brief Modifie certaines informations du descripteur.
     * @param nouveauTitre Nouveau titre.
     * @param nouveauCout Nouveau coût.
     * @param nouvelAcces Nouveau droit d'accès.
     * @param nouvelleCaracteristique Nouvelle caractéristique.
     */
    void modifier(
        const std::string& nouveauTitre,
        double nouveauCout,
        char nouvelAcces,
        const std::string& nouvelleCaracteristique
    );

    /**
     * @brief Vérifie la validité du descripteur.
     * @return true si les informations sont valides, false sinon.
     */
    bool estValide() const;
};

#endif