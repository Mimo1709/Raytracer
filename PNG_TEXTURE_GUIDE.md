# Guide: Générer une texture à partir d'un PNG

## Vue d'ensemble

Votre raytracer supporte maintenant le chargement de textures PNG pour tous les objets géométriques! SFML (Simple and Fast Multimedia Library) gère automatiquement le chargement des fichiers PNG.

## Formats supportés

- **PNG** (recommandé)
- **JPEG**
- **BMP**
- **TIFF**

SFML prend en charge nativement ces formats d'image.

## Utilisation dans les fichiers JSON

### Syntaxe générale

Pour ajouter une texture PNG à n'importe quel objet, utilisez le champ `"texture"`:

```json
{
  "x": 0,
  "y": 0,
  "z": 60,
  "r": 40,
  "color": { "r": 200, "g": 200, "b": 200 },
  "texture": "path/to/your/texture.png"
}
```

### Objets supportés

Les textures PNG fonctionnent avec:
- ✅ **Sphères** (sphere)
- ✅ **Plans** (plane)
- ✅ **Cônes** (cone)
- ✅ **Cylindres** (cylinder)
- ✅ **Triangles** (triangle)
- ✅ **Mandelbulbs** (fractal)

### Alternatives de texture

Vous pouvez aussi utiliser les textures intégrées:

```json
"texture": "chessboard"   // Damier noir et blanc
"texture": "reflection"    // Texture de réflexion
"texture": ""              // Pas de texture (couleur unie)
```

## Exemples

### Sphère avec texture PNG

```json
{
  "x": 0,
  "y": 50,
  "z": 60,
  "r": 60,
  "color": { "r": 220, "g": 60, "b": 0 },
  "texture": "textures/brick.png"
}
```

### Plan avec damier

```json
{
  "axis": "Z",
  "position": 0,
  "color": { "r": 200, "g": 200, "b": 200 },
  "texture": "chessboard"
}
```

### Cône avec texture PNG

```json
{
  "x": 80,
  "y": 20,
  "z": 100,
  "angle": 0.28,
  "height": 100,
  "color": { "r": 180, "g": 0, "b": 220 },
  "texture": "textures/wood.png"
}
```

### Cylindre avec texture PNG

```json
{
  "x": 110,
  "y": 38,
  "z": 0,
  "r": 30,
  "height": 150,
  "color": { "r": 255, "g": 0, "b": 150 },
  "texture": "textures/metal.png"
}
```

## Chemins de fichiers

Les chemins peuvent être:
- **Absolus**: `/home/user/textures/brick.png`
- **Relatifs** (depuis le répertoire courant): `textures/brick.png`
- **Relatifs au répertoire du projet**: `./textures/brick.png`

## Conseils

1. **Résolution**: Utilisez des textures entre 512x512 et 2048x2048 pixels pour un bon équilibre qualité/performance
2. **Format PNG**: Privilégiez PNG pour une meilleure qualité (supporte la transparence alpha)
3. **Chemins relatifs**: Préférez les chemins relatifs pour la portabilité
4. **Coordonnées UV**: Les coordonnées UV varient de 0.0 à 1.0 sur chaque surface

## Architecture interne

Les textures PNG sont chargées via:
- Classe `ImageTexture` qui utilise SFML (`sf::Image::loadFromFile`)
- La classe `TextureFactory` qui centralise la création (`CreateImage()`)
- Supportée par `Renderer::applyTextures()` pour tous les types d'objets

## Dépannage

### "Failed to load image: ..."
- Vérifiez que le chemin est correct
- Assurez-vous que le fichier PNG existe
- Vérifiez les permissions de lecture du fichier
- Testez avec un chemin absolu d'abord

### Texture ne s'affiche pas
- Vérifiez que l'extension du fichier est `.png` (case-sensitive)
- Assurez-vous que le fichier PNG n'est pas corrompu
- Testez avec une texture intégrée ("chessboard" ou "reflection")

## Exemple complet

Voir `example_png_texture.json` pour un exemple complète avec différents objets et textures PNG.
