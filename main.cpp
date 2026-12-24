/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** main
*/

#include <iostream>
#include <string>
#include "include/RayTracer/Core.hpp"

int main(int argc, char** argv)
{
    if (argc < 2 || argc > 3) {
        std::cerr << "Usage: ./raytracer <scene.json> [--headless|-h]\n";
        return 84;
    }

    bool headless = false;
    if (argc == 3) {
        std::string flag(argv[2]);
        if (flag == "--headless" || flag == "-h") {
            headless = true;
        } else {
            std::cerr << "Unknown flag: " << flag << "\n";
            return 84;
        }
    }

    Core core;
    if (headless)
        core.setHeadlessMode(true);
    core.loadMap(argv[1]);
    core.run();
    return 0;
}
