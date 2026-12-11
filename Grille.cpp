// Implémentation de la classe : Grille:: indique que la méthode appartient à Grille.
#include "Grille.hpp"
#include <iostream>
#include <random>
#include <stdexcept>

// Liste d'initialisation : initialise les attributs avant le corps du constructeur.
// L'ordre réel d'initialisation est celui des déclarations dans Grille.hpp.
Grille::Grille(int l, int c, bool t)
    : colonnes(c), lignes(l), tore(t)
{
    // || signifie OU logique. On refuse toute dimension nulle ou négative.
    // throw déclenche une exception et interrompt la construction.
    if (l <= 0 || c <= 0)
        throw std::invalid_argument("Dimensions invalides");

    // vector<int>(colonnes, 0) construit une ligne remplie de zéros.
    // resize crée ici 'lignes' copies indépendantes de cette ligne.
    // Le vecteur étant initialement vide, toutes les cellules sont mortes.
    tableau.resize(lignes, std::vector<int>(colonnes, 0));
}

// Deux boucles imbriquées : i parcourt les lignes, j les colonnes.
// Les bornes sont strictes (<) car le dernier indice valide est taille - 1.
// Coût temporel des initialisations complète/vide/damier/aléatoire : O(lignes * colonnes).
void Grille::initialiserVide()
{
    for (int i = 0; i < lignes; i++)
        for (int j = 0; j < colonnes; j++)
            tableau[i][j] = 0;
}

// Même parcours : on affecte 1 à chaque cellule.
void Grille::initialiserPleine()
{
    for (int i = 0; i < lignes; i++)
        for (int j = 0; j < colonnes; j++)
            tableau[i][j] = 1;
}

// Le modulo % donne le reste de la division entière.
// i + j est pair ou impair : le reste modulo 2 alterne entre 0 et 1.
// Le début de chaque ligne alterne aussi, ce qui crée le damier.
void Grille::initialiserDamier()
{
    for (int i = 0; i < lignes; i++)
        for (int j = 0; j < colonnes; j++)
            tableau[i][j] = (i + j) % 2;
}

void Grille::initialiserAleatoire()
{
    // random_device fournit une graine ; mt19937 est le moteur pseudo-aléatoire.
    // La distribution uniforme fixe l'intervalle inclusif [0, 1].
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(0, 1);

    for (int i = 0; i < lignes; i++)
        for (int j = 0; j < colonnes; j++)
            // Un tirage par cellule avec le même moteur, sans le réinitialiser.
            tableau[i][j] = distrib(gen);
}

// La liste contient des paires (ligne, colonne) en indices commençant à zéro.
// const & évite de copier la liste et interdit sa modification.
void Grille::initialiserListe(const std::vector<std::pair<int, int>>& cases)
{
    // Verifier les coordonnees avant de modifier la grille.
    // Boucle for sur une collection : auto déduit le type pair<int,int>.
    // La référence évite de copier chaque paire ; first et second sont ses valeurs.
    for (const auto& position : cases)
    {
        // Vérifier les bornes avant tout accès avec [] (pas de contrôle automatique).
        if (position.first < 0 || position.first >= lignes ||
            position.second < 0 || position.second >= colonnes)
            throw std::out_of_range("Case hors de la grille");
    }

    // On ne vide la grille qu'après validation de toutes les positions.
    // Les coordonnées répétées ne changent pas le résultat : la cellule vaut 1.
    initialiserVide();
    for (const auto& position : cases)
        tableau[position.first][position.second] = 1;
}

// Afficher ligne par ligne ; const garantit que la grille n'est pas modifiée.
void Grille::afficher() const
{
    for (int i = 0; i < lignes; i++)
    {
        for (int j = 0; j < colonnes; j++)
            std::cout << tableau[i][j] << ' ';
        // Retour à la ligne après la boucle des colonnes, pas après chaque cellule.
        std::cout << '\n';
    }
}

// Voisinage de Moore : 8 directions autour de (ligne, colonne), diagonales incluses.
// di et dj sont les décalages -1, 0, +1. On examine 9 couples, sauf (0,0).
// Complexité O(1) : le nombre de directions est indépendant des dimensions.
int Grille::compterVoisins(int ligne, int colonne) const
{
    int compteur = 0;
    for (int di = -1; di <= 1; di++)
    {
        for (int dj = -1; dj <= 1; dj++)
        {
            // (0,0) désigne la cellule centrale ; continue passe au couple suivant.
            if (di == 0 && dj == 0)
                continue;

            // Coordonnées absolues du voisin à partir des décalages relatifs.
            int i = ligne + di;
            int j = colonne + dj;

            if (tore)
            {
                // Les huit directions sont comptees, meme si elles
                // designent la meme case sur un tres petit tore.
                // Modulo : ramener les indices de l'autre côté si on dépasse un bord.
                // Exemple avec 5 lignes : (-1+5)%5 = 4 ; (5+5)%5 = 0.
                // L'ajout de la dimension évite un reste négatif en C++.
                i = (i + lignes) % lignes;
                j = (j + colonnes) % colonnes;
                // Les cellules valent 0 ou 1 : leur somme compte les vivantes.
                compteur += tableau[i][j];
            }
            // Sans tore, ignorer toute direction qui sort de la grille.
            // && signifie ET : les quatre conditions doivent être vraies.
            else if (i >= 0 && i < lignes && j >= 0 && j < colonnes)
                compteur += tableau[i][j];
        }
    }
    return compteur;
}

// Calcul synchrone d'une génération : toutes les décisions utilisent l'ancien état.
// Temps O(lignes * colonnes), mémoire auxiliaire O(lignes * colonnes).
void Grille::iteration()
{
    // Deuxième grille remplie de 0 : on écrit seulement les cellules qui seront vivantes.
    // Modifier tableau directement fausserait le comptage des voisins suivants.
    std::vector<std::vector<int>> nouvelle(lignes, std::vector<int>(colonnes, 0));

    for (int i = 0; i < lignes; i++)
    {
        for (int j = 0; j < colonnes; j++)
        {
            // Le nombre de voisins est calculé dans tableau, jamais dans nouvelle.
            int voisins = compterVoisins(i, j);
            // Survie : cellule vivante avec exactement 2 ou 3 voisins vivants.
            if (tableau[i][j] == 1)
            {
                if (voisins == 2 || voisins == 3)
                    nouvelle[i][j] = 1;
            }
            // Naissance : cellule morte avec exactement 3 voisins vivants.
            // Dans tous les autres cas, nouvelle[i][j] reste à zéro.
            else if (voisins == 3)
                nouvelle[i][j] = 1;
        }
    }
    // Ne remplacer l'ancienne grille qu'apres tous les calculs.
    // swap échange le contenu des vecteurs sans recopier toutes les cellules (O(1)).
    // nouvelle possède maintenant l'ancienne grille et la libère en fin de méthode.
    tableau.swap(nouvelle);
}

// Réutilisation de iteration() : aucun calcul de génération n'est dupliqué.
// Pour n générations : O(n * lignes * colonnes).
void Grille::iterations(int n)
{
    for (int i = 0; i < n; i++)
        iteration();
}

// Additionner les 0 et les 1 donne le nombre de cellules vivantes.
// Parcours de toute la grille : O(lignes * colonnes).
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
    // Pourcentage = 100 * vivantes / total. 100.0 est un double.
    // static_cast<double> convertit explicitement lignes avant la multiplication,
    // ce qui évite une division entière et conserve les décimales.
    return 100.0 * nombreVivantes() / (static_cast<double>(lignes) * colonnes);
}
