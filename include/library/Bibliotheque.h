#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include "users/Utilisateur.h"
#include <string>
#include "Noeud.h"
#include <vector>

/**
 * @class Bibliotheque
 * @brief Gère une bibliothèque d'images à l'aide d'une liste chaînée simple.
 *
 * Cette classe permet d'ajouter, supprimer, modifier, rechercher,
 * trier, filtrer, sauvegarder et charger des images.
 * Elle prend également en compte les droits d'accès des utilisateurs.
 */
class Bibliotheque {
private:
    Noeud* tete; ///< Pointeur vers le premier élément de la liste chaînée.

public:
    /**
     * @brief Constructeur de la bibliothèque.
     * Initialise une bibliothèque vide.
     */
    Bibliotheque();

    /**
     * @brief Destructeur de la bibliothèque.
     * Libère la mémoire occupée par les nœuds de la liste.
     */
    ~Bibliotheque();

    /**
     * @brief Retourne les images accessibles à un utilisateur.
     * @param utilisateur Utilisateur dont les droits sont vérifiés.
     * @return Vecteur contenant les descripteurs des images accessibles.
     */
    std::vector<DescripteurImage> consulterImages(
        const Utilisateur& utilisateur
    ) const;

    // Interdire la copie superficielle de la liste
    Bibliotheque(const Bibliotheque&) = delete;
    Bibliotheque& operator=(const Bibliotheque&) = delete;

    /**
     * @brief Ajoute une image à la bibliothèque.
     * @param descripteur Descripteur de l'image à ajouter.
     * @return true si l'ajout réussit, false sinon.
     */
    bool ajouterImage(const DescripteurImage& descripteur);

    /**
     * @brief Recherche une image à partir de son numéro.
     * @param numero Numéro unique de l'image recherchée.
     * @return Pointeur vers le nœud trouvé, ou nullptr si absent.
     */
    Noeud* rechercherImage(int numero) const;

    /**
     * @brief Supprime une image de la bibliothèque.
     * @param numero Numéro de l'image à supprimer.
     * @return true si la suppression réussit, false sinon.
     */
    bool supprimerImage(int numero);

    /**
     * @brief Modifie les informations d'une image.
     * @param numero Numéro de l'image à modifier.
     * @param nouveauTitre Nouveau titre de l'image.
     * @param nouveauCout Nouveau coût de l'image.
     * @param nouvelAcces Nouveau niveau d'accès (L ou R).
     * @param nouvelleCaracteristique Nouvelle caractéristique de l'image.
     * @return true si la modification réussit, false sinon.
     */
    bool modifierImage(
        int numero,
        const std::string& nouveauTitre,
        double nouveauCout,
        char nouvelAcces,
        const std::string& nouvelleCaracteristique
    );

    /**
     * @brief Trie les images par coût décroissant.
     */
    void trierParCout();

    /**
     * @brief Filtre les images selon un intervalle de coûts.
     * @param minimum Coût minimal accepté.
     * @param maximum Coût maximal accepté.
     * @return Vecteur contenant les images correspondant à l'intervalle.
     */
    std::vector<DescripteurImage> filtrerParCout(
        double minimum,
        double maximum
    ) const;

    /**
     * @brief Sauvegarde la bibliothèque dans un fichier.
     * @param nomFichier Chemin du fichier de sauvegarde.
     * @return true si la sauvegarde réussit, false sinon.
     */
    bool sauvegarder(const std::string& nomFichier) const;

    /**
     * @brief Charge une bibliothèque depuis un fichier.
     * @param nomFichier Chemin du fichier à charger.
     * @return true si le chargement réussit, false sinon.
     */
    bool charger(const std::string& nomFichier);

    /**
     * @brief Retourne le nombre d'images dans la bibliothèque.
     * @return Nombre total d'images.
     */
    int nombreImages() const;
};

#endif