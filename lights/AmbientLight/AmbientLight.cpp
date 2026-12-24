/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** AmbientLight
*/

#include "AmbientLight.hpp"

using namespace RayTracer;

AmbientLight::AmbientLight() : ALight(Math::Vector3D(0, 0, 0)), intensity(0)
{
}

AmbientLight::AmbientLight(double newIntensity, Math::Vector3D newColor)
    : ALight(newColor), intensity(newIntensity)
{
}

AmbientLight::~AmbientLight() = default;

