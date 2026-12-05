#include "Grille.hpp"
#include <iostream>
#include <random>
#include <stdexcept>

Grille::Grille(int l, int c, bool t)
    : colonnes(c), lignes(l), tore(t)
{
    if (l <= 0 || c <= 0)
        throw std::invalid_argument("Dimensions invalides");

    tableau.resize(lignes, std::vector<int>(colonnes, 0));
}

void Grille::initialiserVide()
{
    for (int i = 0; i < lignes; i++)
        for (int j = 0; j < colonnes; j++)
            tableau[i][j] = 0;
}

void Grille::initialiserPleine()
{
    for (int i = 0; i < lignes; i++)
        for (int j = 0; j < colonnes; j++)
            tableau[i][j] = 1;
}

void Grille::initialiserDamier()
{
    for (int i = 0; i < lignes; i++)
        for (int j = 0; j < colonnes; j++)
            tableau[i][j] = (i + j) % 2;
}

void Grille::initialiserAleatoire()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(0, 1);

    for (int i = 0; i < lignes; i++)
        for (int j = 0; j < colonnes; j++)
            tableau[i][j] = distrib(gen);
}

void Grille::initialiserListe(const std::vector<std::pair<int, int>>& cases)
{
    // Verifier les coordonnees avant de modifier la grille.
    for (const auto& position : cases)
    {
        if (position.first < 0 || position.first >= lignes ||
            position.second < 0 || position.second >= colonnes)
            throw std::out_of_range("Case hors de la grille");
    }

    initialiserVide();
    for (const auto& position : cases)
        tableau[position.first][position.second] = 1;
}

void Grille::afficher() const
{
    for (int i = 0; i < lignes; i++)
    {
        for (int j = 0; j < colonnes; j++)
            std::cout << tableau[i][j] << ' ';
        std::cout << '\n';
    }
}

int Grille::compterVoisins(int ligne, int colonne) const
{
    int compteur = 0;
    for (int di = -1; di <= 1; di++)
    {
        for (int dj = -1; dj <= 1; dj++)
        {
            if (di == 0 && dj == 0)
                continue;

            int i = ligne + di;
            int j = colonne + dj;

            if (tore)
            {
                // Les huit directions sont comptees, meme si elles
                // designent la meme case sur un tres petit tore.
                i = (i + lignes) % lignes;
                j = (j + colonnes) % colonnes;
                compteur += tableau[i][j];
            }
            else if (i >= 0 && i < lignes && j >= 0 && j < colonnes)
                compteur += tableau[i][j];
        }
    }
    return compteur;
}

void Grille::iteration()
{
    std::vector<std::vector<int>> nouvelle(lignes, std::vector<int>(colonnes, 0));

    for (int i = 0; i < lignes; i++)
    {
        for (int j = 0; j < colonnes; j++)
        {
            int voisins = compterVoisins(i, j);
            if (tableau[i][j] == 1)
            {
                if (voisins == 2 || voisins == 3)
                    nouvelle[i][j] = 1;
            }
            else if (voisins == 3)
                nouvelle[i][j] = 1;
        }
    }
    // Ne remplacer l'ancienne grille qu'apres tous les calculs.
    tableau.swap(nouvelle);
}

void Grille::iterations(int n)
{
    for (int i = 0; i < n; i++)
        iteration();
}

int Grille::nombreVivantes() const
{
    int compteur = 0;
    for (int i = 0; i < lignes; i++)
        for (int j = 0; j < colonnes; j++)
            compteur += tableau[i][j];
    return compteur;
}

double Grille::pourcentageVivantes() const
{
    return 100.0 * nombreVivantes() / (static_cast<double>(lignes) * colonnes);
}
