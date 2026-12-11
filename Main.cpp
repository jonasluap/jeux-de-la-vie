// Compilation (depuis la racine du projet) :
// g++ -std=c++17 -g -O0 -Wall -Wextra Main.cpp Grille.cpp -o JeuDeLaVie
// Exécution : ./JeuDeLaVie
// Analyse mémoire :
// valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./JeuDeLaVie
// -g : numéros de ligne ; -O0 : pas d'optimisation ; -Wall/-Wextra : avertissements.
// Valgrind analyse l'exécutable compilé et non les fichiers .cpp.
// Le README contient aussi la procédure CMake et l'interprétation des erreurs.

#include "Grille.hpp"
#include <iostream>
#include <limits>

// Lire une valeur dans un intervalle, sans utiliser une saisie invalide.
// int& valeur : référence vers la variable de l'appelant, que la fonction remplit.
// const char* message : chaîne de caractères utilisée pour afficher l'invite.
// Le bool retourné indique si une valeur valide a été lue (false si fin de fichier).
bool lireEntier(const char* message, int& valeur, int min, int max)
{
    // Répéter jusqu'à obtenir une saisie valide ou atteindre la fin du flux.
    while (true)
    {
        std::cout << message;
        // L'extraction >> tente de lire un entier ; le flux devient faux en cas d'échec.
        if (std::cin >> valeur)
        {
            if (valeur >= min && valeur <= max)
                return true;
        }
        // EOF : arrêter proprement (par exemple Ctrl+D dans un terminal Linux).
        else if (std::cin.eof())
            return false;
        else
        {
            // clear réinitialise les indicateurs d'erreur du flux.
            std::cin.clear();
            // ignore élimine le reste de la ligne invalide jusqu'au caractère '\n'.
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cout << "Valeur invalide.\n";
    }
}

int main()
{
    int lignes, colonnes, mode;
    // numeric_limits<int>::max() fournit la plus grande valeur représentable par int.
    const int max = std::numeric_limits<int>::max();
    // Limite pratique pour une grille affichee dans le terminal.
    // ! inverse le bool ; || court-circuite les appels suivants en cas d'échec.
    if (!lireEntier("Nombre de lignes (1-1000) : ", lignes, 1, 1000) ||
        !lireEntier("Nombre de colonnes (1-1000) : ", colonnes, 1, 1000) ||
        !lireEntier("Mode tore (0 = non, 1 = oui) : ", mode, 0, 1))
        return 0;

    // mode == 1 est une expression booléenne transmise au constructeur.
    Grille grille(lignes, colonnes, mode == 1);
    int choix;
    // do...while : le menu s'affiche au moins une fois, puis recommence jusqu'à 0.
    do
    {
        std::cout << "\n1 - Grille vide\n2 - Grille pleine\n3 - Damier\n"
                  << "4 - Aleatoire\n5 - Liste de cases\n6 - Afficher\n"
                  << "7 - Une iteration\n8 - Plusieurs iterations\n"
                  << "9 - Statistiques\n0 - Quitter\n";
        if (!lireEntier("Choix : ", choix, 0, 9))
            return 0;

        // switch sélectionne la fonctionnalité ; break évite de passer au case suivant.
        // Les choix 1 à 5 initialisent sans afficher automatiquement : choix 6 pour voir.
        switch (choix)
        {
            case 1: grille.initialiserVide(); break;
            case 2: grille.initialiserPleine(); break;
            case 3: grille.initialiserDamier(); break;
            case 4: grille.initialiserAleatoire(); break;
            case 5:
            {
                int n;
                if (!lireEntier("Nombre de cases vivantes : ", n, 0, lignes * colonnes))
                    return 0;
                // Liste dynamique des positions vivantes (ligne, colonne).
                std::vector<std::pair<int, int>> cases;
                for (int i = 0; i < n; i++)
                {
                    int l, c;
                    if (!lireEntier("Ligne (indice a partir de 0) : ", l, 0, lignes - 1) ||
                        !lireEntier("Colonne (indice a partir de 0) : ", c, 0, colonnes - 1))
                        return 0;
                    // push_back ajoute une paire à la fin du vecteur.
                    cases.push_back({l, c});
                }
                grille.initialiserListe(cases);
                break;
            }
            case 6: grille.afficher(); break;
            // Une génération, puis affichage du nouvel état.
            case 7: grille.iteration(); grille.afficher(); break;
            // Plusieurs générations en réutilisant la méthode iterations(n).
            case 8:
            {
                int n;
                if (!lireEntier("Nombre d'iterations : ", n, 0, max))
                    return 0;
                grille.iterations(n);
                grille.afficher();
                break;
            }
            // Les méthodes const consultent les données sans modifier la grille.
            case 9:
                std::cout << "Cellules vivantes : " << grille.nombreVivantes() << '\n'
                          << "Pourcentage : " << grille.pourcentageVivantes() << " %\n";
                break;
        }
    } while (choix != 0);

    // À la fin du main, les objets locaux sont détruits et les vecteurs libèrent leur mémoire.
    return 0;
}
