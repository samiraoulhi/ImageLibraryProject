#include "users/Utilisateur.h"
#include "users/GestionUtilisateurs.h"

#include <cassert>
#include <iostream>

int main() {

    std::cout << "===== TEST DU MODULE UTILISATEURS =====\n";

    // 1. Test du format des codes
    assert(Utilisateur::verifierFormatCode("01-db-99"));
    assert(!Utilisateur::verifierFormatCode("1-db-99"));
    assert(!Utilisateur::verifierFormatCode("01-dbb-99"));

    std::cout << "[OK] Verification du format des codes\n";

    // 2. Creation des utilisateurs
    Utilisateur user1("01-db-99", NiveauAcces::NIVEAU_1);
    Utilisateur user2("02-ab-25", NiveauAcces::NIVEAU_2);

    std::cout << "[OK] Creation des utilisateurs\n";

    // 3. Test des droits niveau 1
    assert(user1.verifierDroits("consulter"));
    assert(!user1.verifierDroits("supprimer"));

    std::cout << "[OK] Droits utilisateur niveau 1\n";

    // 4. Test des droits niveau 2
    assert(user2.verifierDroits("consulter"));
    assert(user2.verifierDroits("supprimer"));

    std::cout << "[OK] Droits utilisateur niveau 2\n";

    // 5. Test des acces aux images
    assert(user1.peutConsulterImage('L'));
    assert(!user1.peutConsulterImage('R'));

    assert(user2.peutConsulterImage('L'));
    assert(user2.peutConsulterImage('R'));

    std::cout << "[OK] Controle d'acces aux images L/R\n";

    // 6. Test de gestion des utilisateurs
    GestionUtilisateurs gestion;

    assert(gestion.ajouterUtilisateur(user1));
    assert(gestion.ajouterUtilisateur(user2));

    assert(gestion.nombreUtilisateurs() == 2);

    std::cout << "[OK] Gestion et ajout des utilisateurs\n";

    // 7. Test d'authentification
    assert(gestion.authentifier("01-db-99") != nullptr);
    assert(gestion.authentifier("99-xx-99") == nullptr);

    std::cout << "[OK] Authentification des utilisateurs\n";
// Test du chargement depuis le fichier
GestionUtilisateurs gestionFichier;

assert(gestionFichier.chargerUtilisateurs("data/utilisateurs.txt"));

assert(gestionFichier.nombreUtilisateurs() == 4);

assert(gestionFichier.authentifier("01-db-99") != nullptr);
assert(gestionFichier.authentifier("02-ab-25") != nullptr);

std::cout << "[OK] Chargement des utilisateurs depuis le fichier\n";
    std::cout << "\nTous les tests sont reussis !\n";

    return 0;
}
