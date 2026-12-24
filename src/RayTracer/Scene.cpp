/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Scene
*/

#include "../../include/RayTracer/Scene.hpp"

namespace RayTracer {

    Scene::Scene()
    {
    }

    Scene::~Scene()
    {
    }

    std::vector<char> Scene::loadMap(std::string scene_file)
    {
        std::ifstream file(scene_file);
        if (!file.is_open()) {
            throw LoaderError("Failed to open scene file: " + scene_file);
        }
            file.seekg(0, std::ios::end);
        std::streamsize size = file.tellg();
        file.seekg(0, std::ios::beg);
        std::vector<char> buffer(size);
        file.read(buffer.data(), size);
        file.close();
        return buffer;
    }
}
