# Jeu de la vie

Projet de programmation orientée objet en C++, CESI, 2e année (2026-2027).
Binôme : Louis Freulet et Robin Lalinne.

Le programme simule le jeu de la vie de Conway, en mode console ou dans une fenêtre graphique (SFML).

## Histoire

Le jeu de la vie a été inventé en 1970 par le mathématicien britannique John Horton Conway. Il a été connu du grand public la même année, grâce à la rubrique « Mathematical Games » de Martin Gardner dans le magazine *Scientific American* (octobre 1970).

C'est un **automate cellulaire** : une grille de cases, les cellules, qui changent d'état à chaque étape selon des règles simples et l'état de leurs voisines. L'idée vient des travaux de John von Neumann dans les années 1940, qui cherchait une machine capable de se reproduire. Conway voulait des règles aussi simples que possible qui produisent pourtant des comportements imprévisibles.

C'est un « jeu à zéro joueur » : on choisit seulement la grille de départ, puis on regarde l'évolution sans intervenir.

Peu après sa publication, on y a découvert :
- le **planeur**, une petite figure qui se déplace en diagonale sur la grille ;
- le **canon à planeurs** de Bill Gosper (1970), qui fabrique des planeurs à l'infini.

| Planeur | Canon à planeurs de Gosper |
|-|-|
| ![Planeur](document/images/planeur.gif) | ![Canon à planeurs](document/images/canon-a-planeurs.gif) |

On a montré plus tard que le jeu de la vie peut, en théorie, faire n'importe quel calcul qu'un ordinateur sait faire.

## Fonctionnement

La grille est faite de cellules. Chaque cellule est **vivante** ou **morte**.

Chaque cellule a **8 voisines** : les cases qui la touchent horizontalement, verticalement et en diagonale. Sur les bords de la grille, les cases hors de la grille ne comptent pas (sauf en grille torique, voir plus bas).

![Les 8 voisines de la cellule jaune](document/images/voisinage.png)

À chaque itération, toutes les cellules changent d'état **en même temps**, selon le nombre de voisines vivantes :

| Cellule | Voisines vivantes | Résultat |
|-|-|-|
| morte | exactement 3 | elle naît |
| morte | autre nombre | elle reste morte |
| vivante | 2 ou 3 | elle survit |
| vivante | moins de 2 | elle meurt (isolement) |
| vivante | plus de 3 | elle meurt (surpopulation) |

![Les quatre cas, pour la cellule encadrée](document/images/regles.png)

**Exemple : le clignotant.** Trois cellules alignées basculent entre horizontal et vertical à chaque itération (`1` = vivante, `0` = morte) :

![Clignotant](document/images/clignotant.gif)

```
Itération 0     Itération 1     Itération 2
0 0 0 0 0       0 0 0 0 0       0 0 0 0 0
0 0 0 0 0       0 0 1 0 0       0 0 0 0 0
0 1 1 1 0       0 0 1 0 0       0 1 1 1 0
0 0 0 0 0       0 0 1 0 0       0 0 0 0 0
0 0 0 0 0       0 0 0 0 0       0 0 0 0 0
```

La cellule du centre a 2 voisines : elle survit. Les deux cellules des bouts n'en ont qu'une : elles meurent. Les cases au-dessus et au-dessous du centre en ont exactement 3 : elles naissent.

La simulation s'arrête quand la grille n'évolue plus, ou après un nombre d'itérations fixé.

### Bonus : les cellules obstacles

Un obstacle est une cellule figée, qui ne change jamais d'état :
- un **obstacle mort** (gris) reste mort, même avec 3 voisines vivantes : c'est un mur ;
- un **obstacle vivant** (rouge) reste vivant, même seul, et compte comme une voisine vivante.

Ci-dessous, un planeur s'écrase sur un mur d'obstacles morts et se fige en carré. L'obstacle vivant, seul dans son coin, ne meurt pas.

![Planeur arrêté par des obstacles](document/images/obstacles.gif)

### Bonus : la grille torique

Avec l'option `--torique`, les bords opposés de la grille se touchent, comme sur un beignet : la voisine de droite d'une case de la dernière colonne est dans la première colonne, et de même entre la première et la dernière ligne. Un planeur qui sort par un bord revient par le bord opposé au lieu de s'écraser.

### Bonus : le calcul parallélisé

Avec l'option `--parallele`, chaque itération est répartie sur plusieurs threads (un par cœur du processeur) : chaque thread calcule un paquet de lignes. Le résultat est exactement le même qu'en séquentiel, en plus rapide sur les grandes grilles.

## Compiler et lancer

### Installation (WSL Ubuntu)

```bash
sudo apt-get install -y build-essential libsfml-dev
make
```

`make` produit l'exécutable `main`.

### Commandes

| Commande | Effet |
|-|-|
| `./main <fichier>` | mode console, 100 itérations au plus |
| `./main <fichier> console <n>` | mode console, `n` itérations au plus |
| `./main <fichier> graphique` | fenêtre graphique, 0,2 s entre deux itérations |
| `./main <fichier> graphique <délai>` | fenêtre graphique, `délai` secondes entre deux itérations |
| `./main --tests` | lance les tests unitaires du dossier `tests/` |

Options (bonus), à ajouter à la fin de la commande : `--torique` (grille torique), `--parallele` (calcul sur plusieurs threads).

Raccourcis : `c` pour `console`, `g` pour `graphique`, `-t` pour `--torique`, `-p` pour `--parallele`.

Exemples :

```bash
./main tests/planeur_initial.txt console 10
./main tests/torique_planeur.txt graphique 0.1 --torique --parallele
./main tests/torique_planeur.txt g -t -p      # la même chose en court, délai par défaut
```

### Fichier d'entrée

La première ligne donne le nombre de lignes puis le nombre de colonnes. Viennent ensuite les lignes de la grille, avec `1` pour une cellule vivante et `0` pour une cellule morte :

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

Pour les obstacles (bonus), on utilise aussi `2` pour un obstacle mort et `3` pour un obstacle vivant.

Si le fichier est introuvable, si la taille est invalide, s'il manque des valeurs ou si une valeur n'est pas `0`, `1`, `2` ou `3`, le programme affiche l'erreur et s'arrête.

### Sortie du mode console

Le programme crée un dossier `<nom_du_fichier>_out` à côté du fichier d'entrée. Par exemple, `planeur_initial.txt` donne `planeur_initial_out/`.

Il y écrit une grille par itération, au même format que le fichier d'entrée. Les obstacles y sont écrits `0` ou `1`, selon qu'ils sont morts ou vivants :
- `iteration_0.txt` : la grille de départ ;
- `iteration_1.txt`, `iteration_2.txt`… : les itérations suivantes, jusqu'à l'arrêt.

### Tests unitaires

`./main --tests` vérifie la grille obtenue après `n` itérations sur des figures connues :

| Test | Ce qui est vérifié |
|-|-|
| clignotant, 1 itération | il passe de l'horizontale à la verticale |
| clignotant, 2 itérations | il revient à sa position de départ |
| bloc, 5 itérations | une figure stable ne change jamais |
| planeur, 4 itérations | il a avancé d'une case en diagonale |
| obstacles, 1 itération | rien ne naît sur un obstacle mort, un obstacle vivant isolé ne meurt pas |
| torique : planeur, 32 itérations | sur une grille torique de 8 × 8, le planeur fait le tour et revient à sa place |
| parallèle : planeur, 4 itérations | le calcul sur plusieurs threads donne le même résultat |
| parallèle : obstacles, 1 itération | idem, avec des obstacles |

Chaque test affiche `[OK]` ou `[ECHEC]`. Le programme renvoie `0` si tous les tests réussissent, `1` sinon.
