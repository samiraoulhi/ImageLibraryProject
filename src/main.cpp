#include <iostream>
#include <string>
#include <vector>
#include <limits>

#include "users/GestionUtilisateurs.h"
#include "library/Bibliotheque.h"
#include "library/Image.h"
#include "library/Noeud.h"

using namespace std;

// Afficher une liste d'images
void afficherImages(const vector<DescripteurImage>& images) {

    if (images.empty()) {
        cout << "\nAucune image trouvee.\n";
        return;
    }

    for (const auto& image : images) {
        cout << "\nNumero : " << image.getNumero() << endl;
        cout << "Titre : " << image.getTitre() << endl;
        cout << "Source : " << image.getSource() << endl;
        cout << "Cout : " << image.getCout() << " euros" << endl;
        cout << "Acces : " << image.getAcces() << endl;
        cout << "Caracteristique : " << image.getCaracteristique() << endl;
        cout << "Chemin image : " << image.getCheminImage() << endl;
        cout << "-----------------------------\n";
    }
}

int main() {

    cout << "====================================\n";
    cout << "       IMAGE LIBRARY PROJECT\n";
    cout << "====================================\n";

    // Chargement des utilisateurs
    GestionUtilisateurs gestion;

    if (!gestion.chargerUtilisateurs("data/utilisateurs.txt")) {
        cout << "Erreur de chargement des utilisateurs.\n";
        return 1;
    }

    // Authentification
    string code;

    cout << "\nEntrez votre code utilisateur : ";
    cin >> code;

    Utilisateur* utilisateur = gestion.authentifier(code);

    if (utilisateur == nullptr ||
        utilisateur->getNiveau() == NiveauAcces::INCONNU) {

        cout << "\nAcces refuse : utilisateur inconnu.\n";
        return 0;
    }

    cout << "\nAuthentification reussie !\n";

    if (utilisateur->getNiveau() == NiveauAcces::NIVEAU_1) {
        cout << "Profil : Niveau 1 (Consultation uniquement)\n";
    } else {
        cout << "Profil : Niveau 2 (Acces complet)\n";
    }

    // Chargement de la bibliotheque
    Bibliotheque bibliotheque;

    if (!bibliotheque.charger("data/libraries/bibliotheque.txt")) {
        cout << "Erreur de chargement de la bibliotheque.\n";
        return 1;
    }

    int choix;

    do {

        cout << "\n========== MENU PRINCIPAL ==========\n";
        cout << "1. Consulter les images\n";
        cout << "2. Ajouter une image\n";
        cout << "3. Supprimer une image\n";
        cout << "4. Modifier une image\n";
        cout << "5. Trier les images par cout\n";
        cout << "6. Filtrer les images par cout\n";
        cout << "7. Sauvegarder la bibliotheque\n";
        cout << "8. Afficher une image avec OpenCV\n";
        cout << "0. Quitter\n";
        cout << "====================================\n";

        cout << "Votre choix : ";
        cin >> choix;

        switch (choix) {

        // CONSULTATION
        case 1: {

            if (!utilisateur->verifierDroits("consulter")) {
                cout << "Operation interdite.\n";
                break;
            }

            auto images = bibliotheque.consulterImages(*utilisateur);

            cout << "\n===== BIBLIOTHEQUE =====\n";
            afficherImages(images);

            break;
        }

        // AJOUT
        case 2: {

            if (!utilisateur->verifierDroits("ajouter")) {
                cout << "Acces refuse : droits insuffisants.\n";
                break;
            }

            string source, titre, caracteristique, cheminImage;
            int numero;
            double coutImage;
            char acces;

            cout << "Source : ";
            cin >> source;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Titre : ";
            getline(cin, titre);

            cout << "Numero : ";
            cin >> numero;

            cout << "Cout : ";
            cin >> coutImage;

            cout << "Acces (L ou R) : ";
            cin >> acces;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Caracteristique : ";
            getline(cin, caracteristique);

            cout << "Chemin du fichier image : ";
            getline(cin, cheminImage);

            // Création du descripteur avec le chemin
            DescripteurImage image(
                source,
                titre,
                numero,
                coutImage,
                acces,
                caracteristique,
                cheminImage
            );

            if (bibliotheque.ajouterImage(image)) {
                cout << "Image ajoutee avec succes.\n";
            } else {
                cout << "Erreur : image invalide ou numero deja utilise.\n";
            }

            break;
        }

        // SUPPRESSION
        case 3: {

            if (!utilisateur->verifierDroits("supprimer")) {
                cout << "Acces refuse : droits insuffisants.\n";
                break;
            }

            int numero;

            cout << "Numero de l'image a supprimer : ";
            cin >> numero;

            if (bibliotheque.supprimerImage(numero)) {
                cout << "Image supprimee.\n";
            } else {
                cout << "Image introuvable.\n";
            }

            break;
        }

        // MODIFICATION
        case 4: {

            if (!utilisateur->verifierDroits("modifier")) {
                cout << "Acces refuse : droits insuffisants.\n";
                break;
            }

            int numero;
            string titre, caracteristique;
            double coutImage;
            char acces;

            cout << "Numero de l'image a modifier : ";
            cin >> numero;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Nouveau titre : ";
            getline(cin, titre);

            cout << "Nouveau cout : ";
            cin >> coutImage;

            cout << "Nouvel acces (L ou R) : ";
            cin >> acces;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Nouvelle caracteristique : ";
            getline(cin, caracteristique);

            if (bibliotheque.modifierImage(
                numero, titre, coutImage, acces, caracteristique)) {

                cout << "Image modifiee avec succes.\n";
            } else {
                cout << "Modification impossible.\n";
            }

            break;
        }

        // TRI
        case 5: {

            if (!utilisateur->verifierDroits("trier")) {
                cout << "Acces refuse : droits insuffisants.\n";
                break;
            }

            bibliotheque.trierParCout();

            cout << "Images triees par cout decroissant.\n";

            break;
        }

        // FILTRAGE
        case 6: {

            if (!utilisateur->verifierDroits("filtrer")) {
                cout << "Acces refuse : droits insuffisants.\n";
                break;
            }

            double minimum, maximum;

            cout << "Cout minimum : ";
            cin >> minimum;

            cout << "Cout maximum : ";
            cin >> maximum;

            auto images = bibliotheque.filtrerParCout(minimum, maximum);

            cout << "\n===== RESULTAT DU FILTRAGE =====\n";
            afficherImages(images);

            break;
        }

        // SAUVEGARDE
        case 7: {

            if (!utilisateur->verifierDroits("sauvegarder")) {
                cout << "Acces refuse : droits insuffisants.\n";
                break;
            }

            if (bibliotheque.sauvegarder(
                "data/libraries/bibliotheque.txt")) {

                cout << "Bibliotheque sauvegardee.\n";
            } else {
                cout << "Erreur de sauvegarde.\n";
            }

            break;
        }

        // AFFICHAGE OPENCV
        case 8: {

            int numero;

            cout << "Numero de l'image a afficher : ";
            cin >> numero;

            Noeud* noeud = bibliotheque.rechercherImage(numero);

            if (noeud == nullptr) {
                cout << "Image introuvable.\n";
                break;
            }

            const DescripteurImage& descripteur =
                noeud->getDescripteur();

            // Vérification des droits avant le chargement
            if (!utilisateur->peutConsulterImage(descripteur.getAcces())) {
                cout << "Acces refuse a cette image.\n";
                break;
            }

            // Récupération du chemin enregistré
            string chemin = descripteur.getCheminImage();

            if (chemin.empty()) {
                cout << "Aucun fichier image associe a cette image.\n";
                break;
            }

            Image image(chemin);

            if (image.charger()) {
                cout << "Affichage de l'image avec OpenCV...\n";
                image.afficher();
            } else {
                cout << "Impossible de charger l'image : "
                     << chemin << endl;
            }

            break;
        }

        case 0:
            cout << "Fermeture de l'application.\n";
            break;

        default:
            cout << "Choix invalide.\n";
        }

    } while (choix != 0);

    return 0;
}