#include "Grille.hpp"
#include <iostream>
#include <limits>

// Lire une valeur dans un intervalle, sans utiliser une saisie invalide.
bool lireEntier(const char* message, int& valeur, int min, int max)
{
    while (true)
    {
        std::cout << message;
        if (std::cin >> valeur)
        {
            if (valeur >= min && valeur <= max)
                return true;
        }
        else if (std::cin.eof())
            return false;
        else
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cout << "Valeur invalide.\n";
    }
}

int main()
{
    int lignes, colonnes, mode;
    const int max = std::numeric_limits<int>::max();
    // Limite pratique pour une grille affichee dans le terminal.
    if (!lireEntier("Nombre de lignes (1-1000) : ", lignes, 1, 1000) ||
        !lireEntier("Nombre de colonnes (1-1000) : ", colonnes, 1, 1000) ||
        !lireEntier("Mode tore (0 = non, 1 = oui) : ", mode, 0, 1))
        return 0;

    Grille grille(lignes, colonnes, mode == 1);
    int choix;
    do
    {
        std::cout << "\n1 - Grille vide\n2 - Grille pleine\n3 - Damier\n"
                  << "4 - Aleatoire\n5 - Liste de cases\n6 - Afficher\n"
                  << "7 - Une iteration\n8 - Plusieurs iterations\n"
                  << "9 - Statistiques\n0 - Quitter\n";
        if (!lireEntier("Choix : ", choix, 0, 9))
            return 0;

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
                std::vector<std::pair<int, int>> cases;
                for (int i = 0; i < n; i++)
                {
                    int l, c;
                    if (!lireEntier("Ligne (indice a partir de 0) : ", l, 0, lignes - 1) ||
                        !lireEntier("Colonne (indice a partir de 0) : ", c, 0, colonnes - 1))
                        return 0;
                    cases.push_back({l, c});
                }
                grille.initialiserListe(cases);
                break;
            }
            case 6: grille.afficher(); break;
            case 7: grille.iteration(); grille.afficher(); break;
            case 8:
            {
                int n;
                if (!lireEntier("Nombre d'iterations : ", n, 0, max))
                    return 0;
                grille.iterations(n);
                grille.afficher();
                break;
            }
            case 9:
                std::cout << "Cellules vivantes : " << grille.nombreVivantes() << '\n'
                          << "Pourcentage : " << grille.pourcentageVivantes() << " %\n";
                break;
        }
    } while (choix != 0);

    return 0;
}
