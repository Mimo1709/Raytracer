/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Colors implementation
*/

#include "Colors.hpp"

namespace Colors {
    Math::Vector3D red() { return {1.0, 0.0, 0.0}; }
    Math::Vector3D blue() { return {0.53, 0.81, 0.98}; }
    Math::Vector3D white() { return {1.0, 1.0, 1.0}; }
    Math::Vector3D green() { return {0.2, 0.8, 0.2}; }
    Math::Vector3D yellow() { return {1.0, 1.0, 0.0}; }
}
