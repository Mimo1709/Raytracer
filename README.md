# 🔮 Raytracer

**Un moteur de rendu 3D en C++20 qui fabrique des images en suivant le trajet de la lumière.**

On décrit une scène dans un fichier JSON : des objets, des lumières, une caméra. Pour chaque pixel, le programme lance des rayons, calcule ce qu'ils touchent, puis en déduit les couleurs, les ombres et les reflets. Aucun moteur 3D existant : les calculs sont faits à la main.

![Une sphère, un cône et un cylindre](screenshots/formes.gif)

## Ce qu'il sait faire

- **Des formes variées** : sphères, plans, cônes, cylindres, triangles, tores, tanglecubes, une fractale 3D (Mandelbulb) et des modèles `.obj`
- **Une lumière crédible** : lumières ambiante, directionnelles et ponctuelles, ombres portées, reflets et occlusion ambiante
- **Des matières et des décors** : textures depuis une image, damier, ciel panoramique
- **Des bords nets** grâce à l'anticrénelage, y compris une version adaptative qui concentre le calcul là où il est utile
- **Des scènes réutilisables** : une scène peut en inclure une autre

## Galerie

Toutes ces images sortent du moteur. Les scènes sont dans `scenes/galerie/`.

![Travelling entre les colonnes d'un temple au couchant](screenshots/temple.gif)

| | |
|---|---|
| ![Traversée d'une grille de cylindres](screenshots/grille.gif) | ![Spirale de sphères autour d'une colonne](screenshots/spirale.gif) |
| ![Double hélice](screenshots/double_helice.gif) | ![Tour de caméra autour d'un flocon de sphères](screenshots/tour_de_camera.gif) |
| ![Mandelbulb, une fractale 3D](screenshots/mandelbulb.jpg) | ![Flocon de sphères](screenshots/flocon_de_spheres.jpg) |

## Pensé pour la vitesse et l'extension

- **Un arbre de volumes (BVH)** évite de tester chaque rayon contre tous les objets. Le repo contient des scènes de 500, 1 500 et 10 000 objets pour le mettre à l'épreuve.
- **Plusieurs threads** se partagent l'image.
- **Des plugins** : chaque forme et chaque lumière est compilée dans sa propre bibliothèque `.so`.

## Essayer

Sous Linux (Ubuntu / Debian), avec SFML 2 :

```sh
sudo apt install g++ make libsfml-dev
make

./raytracer scenes/galerie/formes.json               # affiche le rendu dans une fenêtre
./raytracer scenes/galerie/formes.json --headless    # sans fenêtre
```

L'image finale est enregistrée dans `output.png`. Lancez les commandes depuis la racine du projet.

Une scène ressemble à ça :

```json
{
  "camera": {
    "resolution": { "width": 1920, "height": 1080 },
    "position": { "x": 250, "y": -200, "z": 150 },
    "target": { "x": 0, "y": 0, "z": 60 },
    "rotation": { "x": 0, "y": 0, "z": 0 },
    "fieldOfView": 75.0
  },
  "primitives": {
    "spheres": [
      { "x": 0, "y": 0, "z": 60, "r": 50, "color": { "r": 255, "g": 50, "b": 50 }, "texture": "normal" }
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

## S'y retrouver dans le code

| Dossier | Contenu |
|---|---|
| `src/`, `include/` | Le moteur : caméra, rayons, rendu, BVH, lecture des scènes |
| `plugins/` | Les formes |
| `lights/` | Les lumières |
| `textures/` | Les textures |
| `scenes/` | Des scènes prêtes à rendre |

## Contexte

Projet réalisé en équipe de 4 pendant mes études à EPITECH. Mes coéquipiers ont préféré ne pas être cités.
