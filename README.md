# 🔮 Raytracer

🇬🇧 English · [🇫🇷 Version française](README.fr.md)

**A 3D rendering engine in C++20 that creates images by following the path of light.**

![A sphere, a cone and a cylinder](screenshots/formes.gif)

You describe a scene in a file: objects, lights, a camera. The engine computes the image pixel by pixel, with its shadows and reflections. No existing 3D engine: all the maths is written by hand.

`C++20` `Object-oriented programming` `SFML` `Plugins` `Multithreading` `3D maths`

**Contents:** [Gallery](#gallery) · [The project](#the-project) · [Technologies](#technologies) · [How it works](#how-it-works) · [Features](#features) · [What we learned](#what-we-learned) · [Usage](#usage)

## Gallery

All these images come out of the engine. The scenes are in `scenes/galerie/`.

![Moving between the columns of a temple at sunset](screenshots/temple.gif)

| | |
|---|---|
| ![Flying through a grid of cylinders](screenshots/grille.gif) | ![Spiral of spheres around a column](screenshots/spirale.gif) |
| ![Double helix](screenshots/double_helice.gif) | ![Camera orbiting a snowflake of spheres](screenshots/tour_de_camera.gif) |
| ![Mandelbulb, a 3D fractal](screenshots/mandelbulb.jpg) | ![Snowflake of spheres](screenshots/flocon_de_spheres.jpg) |

## The project

Ray tracing is the technique behind the computer-generated images in films, and more and more behind those in video games. The idea is to copy the way we see: light hits objects, then reaches the eye. Since almost all of that light gets lost on the way, we follow the path backwards, starting from the eye.

The project had two goals:

1. **Understand how a 3D image is born**, by writing the geometry, the light and the shadows ourselves.
2. **Build a program that can grow.** Adding a shape or a light should not mean rewriting the engine. That is why each of them is a plugin, loaded at run time.

The project was built by a team of 4 during my studies at EPITECH, in April and May 2026. My teammates preferred not to be named.

## Technologies

| Tool | What it is for |
|---|---|
| **C++20** | The whole engine, about 6,000 lines |
| **SFML 2** | Opening the window, reading and saving images |
| **Dynamic libraries** (`dlopen`) | Loading shapes and lights as plugins |
| **`std::thread`** | Splitting the image between processor cores |
| **JSON** | Describing the scenes, with a parser written for the project |
| **Make** | Building the engine and its plugins |

## How it works

**1. Cast one ray per pixel.** It starts from the camera, goes through the pixel and flies into the scene.

**2. Find what it hits.** Each shape has its own equation. For a sphere, it is a quadratic equation. For a triangle, the Möller–Trumbore algorithm. For the fractal, the ray moves forward in small steps until it brushes the surface.

**3. Compute the light.** From the point that was hit, a new ray goes towards each lamp. If it meets an object, the point is in shadow. If not, the Phong model gives the colour and the small bright highlight.

**4. Follow the reflections.** On a mirror, the ray bounces and everything starts again, up to three times.

**5. Smooth the edges.** Several rays are cast per pixel and averaged. In adaptive mode, only the pixels that need it get more.

### Why it is fast

Testing every ray against every object quickly becomes endless. So the engine sorts the objects into a **tree of boxes (BVH)**: if a ray misses a box, everything inside is skipped at once. The result: on a scene with 10,000 spheres, the same image comes out **almost 3 times faster** (16 s instead of 46 s on 2 cores).

The image is also cut into strips, computed at the same time by all the cores.

### How it extends

The engine only knows interfaces: `IPrimitive` for shapes, `ILight` for lights, `ITexture` for materials. Factories create the objects. Each shape and each light is compiled into its own `.so` file, loaded while the program runs.

## Features

- **Shapes**: spheres, planes, cones, cylinders, triangles, a 3D fractal (Mandelbulb) and `.obj` models
- **Lights**: ambient, directional and point lights, with cast shadows
- **Ambient occlusion**, which darkens creases and corners for more realism
- **Materials**: mirror, chessboard, or any image
- **Panoramic skies** around the scene
- **Automatic reload**: edit the scene file and the image is computed again by itself
- **Reusable scenes**: a scene can include another one

## What we learned

**Maths feels different when you can see it.** Dot products, vectors, quadratic equations: one wrong sign, and the shadow falls on the wrong side.

**You feel a good architecture when you add something.** With interfaces and plugins, a new shape has its own folder and its own calculations, without touching anyone else's. That is what lets four people work on the same engine.

**The right algorithm comes before small optimisations.** The BVH avoids calculations, while everything else only speeds them up.

**Parallelism takes discipline.** Each thread has its own strip of the image and its own random number generator, so that none gets in another's way.

## Usage

### Install

On Linux (Ubuntu / Debian), with SFML 2:

```sh
sudo apt install g++ make libsfml-dev
git clone https://github.com/Mimo1709/Raytracer.git
cd Raytracer
make
```

### Render an image

```sh
./raytracer scenes/galerie/formes.json               # shows the render in a window
./raytracer scenes/galerie/formes.json --headless    # no window
```

The final image is saved to `output.png`. Run the commands from the root of the project.

### Create your own scene

A scene is a JSON file:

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

| Setting | Effect |
|---|---|
| `target` | The point the camera looks at. Without it, it aims at the centre of the scene |
| `antialiasing` | `3` casts 3 × 3 rays per pixel: sharper, but slower |
| `texture` | On an object: `"reflection"` (mirror), `"chessboard"` or the path to an image |

Leave the window open and edit the file: the render updates each time you save.

## Finding your way around the code

| Folder | Contents |
|---|---|
| `src/`, `include/` | The engine: camera, rays, rendering, BVH, scene loading |
| `plugins/` | The shapes |
| `lights/` | The lights |
| `textures/` | Materials, images and skies |
| `models/` | `.obj` 3D models |
| `scenes/galerie/` | The gallery scenes |
| `scenes/tests/` | The test scenes |
| `docs/` | Notes on the factories and the textures (in French) |
