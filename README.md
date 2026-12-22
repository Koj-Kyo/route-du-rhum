# Route du Rhum

Projet de cours en C++ portant sur la gestion d'une course de voile de la Route du Rhum.

## Objectif

Le projet vise à représenter une course, ses bateaux et ses catégories, ainsi que les
personnes et partenaires associés. Les fonctionnalités prévues sont notamment :

- gérer les bateaux participants ;
- enregistrer les catégories de bateaux ;
- associer un skipper à chaque bateau ;
- gérer les routeurs et les sponsors associés aux bateaux ;
- conserver les palmarès des skippers ;
- afficher les classements absolus et par catégorie ;
- afficher les vainqueurs de catégorie ;
- afficher les meilleurs sponsors.

## Organisation des classes

- `Personne` constitue la base commune aux personnes décrites dans le projet.
- `Skipper` hérite de `Personne` et contient l'âge, la présentation, les antécédents
  médicaux et une liste de `Palmares`.
- `Routeur` hérite aussi de `Personne` et indique les principales courses réalisées
  ainsi que le nombre de bateaux routés.
- `Bateau` est associé à une `Categorie`, possède un skipper, une liste de routeurs
  et une liste de sponsors. Il conserve aussi sa longueur, sa largeur, son état
  d'abandon et son temps de traversée.
- `Categorie` définit le nom d'une catégorie, le type de coque et les longueurs
  minimale et maximale.
- `Palmares` décrit le nom d'une course, son année et le classement obtenu.
- `Sponsor` contient les coordonnées du sponsor et le nom de son contact.
- `Course` rassemble les bateaux, catégories, personnes et sponsors d'une édition.
  Elle expose les méthodes prévues pour afficher les différents classements,
  les vainqueurs de catégorie et les meilleurs sponsors.

## Relations principales

```text
Personne
├── Skipper ──> Palmares
└── Routeur

Course
├── Bateau
│   ├── Categorie
│   ├── Skipper
│   ├── Routeurs
│   └── Sponsors
├── Categories
├── Personnes
└── Sponsors
```

## État actuel du projet

Le dépôt contient actuellement des déclarations de classes dans des fichiers
d'en-tête C++. Les implémentations des méthodes et les éventuels fichiers sources
ne sont pas présents dans l'état actuel du dépôt.

Le projet ne dispose donc pas encore d'instructions de compilation ou d'exécution.
Ces éléments devront être ajoutés lorsque les fichiers d'implémentation et un
système de compilation auront été mis en place.