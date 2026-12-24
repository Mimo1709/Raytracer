# 🔮 Raytracer

[🇬🇧 English version](README.md) · 🇫🇷 Français

**Un moteur de rendu 3D en C++20 qui fabrique des images en suivant le trajet de la lumière.**

![Une sphère, un cône et un cylindre](screenshots/formes.gif)

On décrit une scène dans un fichier : des objets, des lumières, une caméra. Le moteur calcule l'image pixel par pixel, avec ses ombres et ses reflets. Aucun moteur 3D existant : toutes les mathématiques sont écrites à la main.

`C++20` `Programmation orientée objet` `SFML` `Plugins` `Multithreading` `Mathématiques 3D`

**Sommaire :** [Galerie](#galerie) · [Le projet](#le-projet) · [Technologies](#technologies) · [Comment ça marche](#comment-ça-marche) · [Ce qu'il sait faire](#ce-quil-sait-faire) · [Ce qu'on a appris](#ce-quon-a-appris) · [Utiliser le projet](#utiliser-le-projet)

## Galerie

Toutes ces images sortent du moteur. Les scènes sont dans `scenes/galerie/`.

![Travelling entre les colonnes d'un temple au couchant](screenshots/temple.gif)

| | |
|---|---|
| ![Traversée d'une grille de cylindres](screenshots/grille.gif) | ![Spirale de sphères autour d'une colonne](screenshots/spirale.gif) |
| ![Double hélice](screenshots/double_helice.gif) | ![Tour de caméra autour d'un flocon de sphères](screenshots/tour_de_camera.gif) |
| ![Mandelbulb, une fractale 3D](screenshots/mandelbulb.jpg) | ![Flocon de sphères](screenshots/flocon_de_spheres.jpg) |

## Le projet

Le lancer de rayons (*ray tracing*) est la technique derrière les images de synthèse du cinéma, et de plus en plus celle des jeux vidéo. L'idée est de reproduire la façon dont on voit : la lumière touche les objets, puis arrive à l'œil. Comme presque toute la lumière se perd en route, on fait le chemin à l'envers, en partant de l'œil.

Le but du projet était double :

1. **Comprendre comment naît une image 3D**, en écrivant nous-mêmes la géométrie, la lumière et les ombres.
2. **Construire un programme qui peut grandir.** Ajouter une forme ou une lumière ne doit pas obliger à réécrire le moteur. C'est pour ça que chacune est un plugin, chargé au lancement.

Le projet a été réalisé en équipe de 4, pendant mes études à EPITECH, en avril et mai 2026.

## Technologies

| Outil | À quoi il sert |
|---|---|
| **C++20** | Tout le moteur, environ 6 000 lignes |
| **SFML 2** | Ouvrir la fenêtre, lire et enregistrer les images |
| **Bibliothèques dynamiques** (`dlopen`) | Charger les formes et les lumières sous forme de plugins |
| **`std::thread`** | Répartir l'image entre les cœurs du processeur |
| **JSON** | Décrire les scènes, avec un lecteur écrit pour le projet |
| **Make** | Compiler le moteur et ses plugins |

## Comment ça marche

**1. Lancer un rayon par pixel.** Il part de la caméra, traverse le pixel et file dans la scène.

**2. Trouver ce qu'il touche.** Chaque forme a sa propre équation. Pour une sphère, c'est une équation du second degré. Pour un triangle, l'algorithme de Möller–Trumbore. Pour la fractale, le rayon avance par petits pas jusqu'à frôler la surface.

**3. Calculer la lumière.** Depuis le point touché, un nouveau rayon part vers chaque lampe. S'il rencontre un objet, le point est à l'ombre. Sinon, le modèle de Phong donne la couleur et le petit reflet brillant.

**4. Suivre les reflets.** Sur un miroir, le rayon rebondit et tout recommence, jusqu'à trois fois.

**5. Lisser les bords.** On lance plusieurs rayons par pixel et on fait la moyenne. En mode adaptatif, seuls les pixels qui en ont besoin en reçoivent davantage.

### Pourquoi c'est rapide

Tester chaque rayon contre chaque objet devient vite interminable. Le moteur range donc les objets dans un **arbre de boîtes (BVH)** : si un rayon rate une boîte, tout son contenu est ignoré d'un coup. Résultat : sur une scène de 10 000 sphères, la même image sort **presque 3 fois plus vite** (16 s au lieu de 46 s sur 2 cœurs).

L'image est aussi découpée en bandes, calculées en même temps par tous les cœurs.

### Comment il s'étend

Le moteur ne connaît que des interfaces : `IPrimitive` pour les formes, `ILight` pour les lumières, `ITexture` pour les matières. Des *factories* créent les objets. Chaque forme et chaque lumière est compilée dans son propre fichier `.so`, chargé pendant l'exécution.

## Ce qu'il sait faire

- **Des formes** : sphères, plans, cônes, cylindres, triangles, une fractale 3D (Mandelbulb) et des modèles `.obj`
- **Des lumières** : ambiante, directionnelles et ponctuelles, avec ombres portées
- **Une occlusion ambiante**, qui assombrit les creux et les coins pour plus de réalisme
- **Des matières** : miroir, damier, ou n'importe quelle image
- **Des ciels panoramiques** autour de la scène
- **Un rechargement automatique** : on modifie le fichier de la scène, l'image se recalcule toute seule
- **Des scènes réutilisables** : une scène peut en inclure une autre

## Ce qu'on a appris

**Les maths prennent un autre sens quand on les voit.** Produits scalaires, vecteurs, équations du second degré : une erreur de signe, et l'ombre part du mauvais côté.

**Une bonne architecture se sent quand on ajoute quelque chose.** Avec des interfaces et des plugins, une nouvelle forme a son dossier et ses calculs, sans toucher à ceux des autres. C'est ce qui permet de travailler à quatre sur le même moteur.

**Le bon algorithme passe avant les petites optimisations.** Le BVH évite des calculs, là où tout le reste ne fait que les accélérer.

**Le parallélisme demande de la rigueur.** Chaque thread a sa bande d'image et son propre générateur de nombres aléatoires, pour ne jamais gêner les autres.

## Utiliser le projet

### Installer

Sous Linux (Ubuntu / Debian), avec SFML 2 :

```sh
sudo apt install g++ make libsfml-dev
git clone https://github.com/Mimo1709/Raytracer.git
cd Raytracer
make
```

### Rendre une image

```sh
./raytracer scenes/galerie/formes.json               # affiche le rendu dans une fenêtre
./raytracer scenes/galerie/formes.json --headless    # sans fenêtre
```

L'image finale est enregistrée dans `output.png`. Lancez les commandes depuis la racine du projet.

### Créer sa propre scène

Une scène est un fichier JSON :

```json
{
  "camera": {
    "resolution": { "width": 1920, "height": 1080 },
    "position": { "x": 250, "y": -200, "z": 150 },
    "target": { "x": 0, "y": 0, "z": 60 },
    "rotation": { "x": 0, "y": 0, "z": 0 },
    "fieldOfView": 75.0,
    "antialiasing": 3
  },
  "primitives": {
    "spheres": [
      { "x": 0, "y": 0, "z": 60, "r": 50, "color": { "r": 255, "g": 50, "b": 50 } }
    ]
  },
  "lights": {
    "ambient": 0.2,
    "diffuse": 0.8,
    "point": [
      { "x": 400, "y": -300, "z": 400, "intensity": 3.0, "color": { "r": 255, "g": 255, "b": 255 } }
    ],
    "directional": []
  }
}
```

| Réglage | Effet |
|---|---|
| `target` | Le point que la caméra regarde. Sans lui, elle vise le centre de la scène |
| `antialiasing` | `3` lance 3 × 3 rayons par pixel : plus net, mais plus lent |
| `texture` | Sur un objet : `"reflection"` (miroir), `"chessboard"` (damier) ou le chemin d'une image |

Laissez la fenêtre ouverte et modifiez le fichier : le rendu se met à jour à chaque sauvegarde.

## S'y retrouver dans le code

| Dossier | Contenu |
|---|---|
| `src/`, `include/` | Le moteur : caméra, rayons, rendu, BVH, lecture des scènes |
| `plugins/` | Les formes |
| `lights/` | Les lumières |
| `textures/` | Les matières, les images et les ciels |
| `models/` | Des modèles 3D `.obj` |
| `scenes/galerie/` | Les scènes de la galerie |
| `scenes/tests/` | Les scènes de test |
| `docs/` | Des notes sur les factories et les textures |
