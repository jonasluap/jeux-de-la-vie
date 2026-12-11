// Protection d'inclusion : le contenu de ce .hpp n'est traité qu'une fois
// par unité de compilation, même si plusieurs fichiers l'incluent.
#ifndef GRILLE_HPP
#define GRILLE_HPP

// vector : tableau dynamique (mémoire gérée automatiquement).
// utility : fournit pair, qui regroupe deux coordonnées.
#include <vector>
#include <utility>

// La classe contient l'état de la simulation et les opérations sur cet état.
// Le main gère uniquement les saisies et le menu.
class Grille
{
// Encapsulation : les attributs ne sont accessibles directement que depuis
// les méthodes de Grille, ce qui aide à maintenir des cellules valant 0 ou 1.
private:
    int colonnes;
    int lignes;
    // Vecteur de lignes, chaque ligne étant un vecteur d'entiers.
    // tableau[i][j] : ligne i, colonne j. Les indices commencent à 0.
    // 0 = morte, 1 = vivante. Pas de new[] ni delete[] à gérer soi-même.
    std::vector<std::vector<int>> tableau;
    // true : les bords opposés sont reliés ; false : bords fixes.
    bool tore;

    // Méthode privée : calcul interne utilisé lors d'une génération.
    // const final : la méthode ne modifie pas l'objet courant.
    int compterVoisins(int ligne, int colonne) const;

public:
    // Constructeur : reçoit lignes, colonnes et activation du tore.
    Grille(int l, int c, bool t);

    // Méthodes non const : elles changent l'état des cellules.
    void initialiserVide();
    void initialiserPleine();
    void initialiserDamier();
    void initialiserAleatoire();
    // pair<int,int> = (ligne, colonne). & évite une copie du vecteur ;
    // const empêche de modifier la liste reçue.
    void initialiserListe(const std::vector<std::pair<int, int>>& cases);

    // Lecture seule : afficher ne modifie pas la grille.
    void afficher() const;
    // Une génération, puis répétition de cette opération n fois.
    void iteration();
    void iterations(int n);
    // Statistiques : int pour un décompte, double pour les décimales.
    int nombreVivantes() const;
    double pourcentageVivantes() const;
};

#endif
