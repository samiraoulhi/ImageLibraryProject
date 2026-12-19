#include <iostream>
#include <string>

#include "users/GestionUtilisateurs.h"
#include "library/Bibliotheque.h"

int main() {

    std::cout << "====================================\n";
    std::cout << "      IMAGE LIBRARY PROJECT\n";
    std::cout << "====================================\n";

    // Chargement des utilisateurs
    GestionUtilisateurs gestion;

    if (!gestion.chargerUtilisateurs("data/utilisateurs.txt")) {
        std::cout << "Erreur : impossible de charger les utilisateurs.\n";
        return 1;
    }

    // Authentification
    std::string code;

    std::cout << "\nEntrez votre code utilisateur : ";
    std::cin >> code;

    // authentifier retourne un pointeur Utilisateur*
    Utilisateur* utilisateur = gestion.authentifier(code);

    // Vérification des droits
    if (utilisateur == nullptr ||
        utilisateur->getNiveau() == NiveauAcces::INCONNU) {

        std::cout << "\nAcces refuse : utilisateur inconnu.\n";
        return 0;
    }

    std::cout << "\nAuthentification reussie !\n";

    // Chargement de la bibliothèque
    Bibliotheque bibliotheque;

    if (!bibliotheque.charger("data/libraries/bibliotheque.txt")) {
        std::cout << "Erreur : impossible de charger la bibliotheque.\n";
        return 1;
    }

    // Consultation des images autorisées
    auto images = bibliotheque.consulterImages(*utilisateur);

    std::cout << "\n===== VOTRE BIBLIOTHEQUE =====\n";

    if (images.empty()) {
        std::cout << "Aucune image accessible.\n";
    } else {
        for (const auto& image : images) {
            std::cout << "Numero : " << image.getNumero() << "\n";
            std::cout << "Titre : " << image.getTitre() << "\n";
            std::cout << "Source : " << image.getSource() << "\n";
            std::cout << "Cout : " << image.getCout() << " euros\n";
            std::cout << "Acces : " << image.getAcces() << "\n";
            std::cout << "-------------------------\n";
        }
    }

    return 0;
}