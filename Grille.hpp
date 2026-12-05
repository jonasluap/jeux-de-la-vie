#ifndef GRILLE_HPP
#define GRILLE_HPP

#include <vector>
#include <utility>

class Grille
{
private:
    int colonnes;
    int lignes;
    std::vector<std::vector<int>> tableau;
    bool tore;

    int compterVoisins(int ligne, int colonne) const;

public:
    Grille(int l, int c, bool t);

    void initialiserVide();
    void initialiserPleine();
    void initialiserDamier();
    void initialiserAleatoire();
    void initialiserListe(const std::vector<std::pair<int, int>>& cases);

    void afficher() const;
    void iteration();
    void iterations(int n);
    int nombreVivantes() const;
    double pourcentageVivantes() const;
};

#endif
