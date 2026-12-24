/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** DirectionalLight
*/

#include "DirectionalLight.hpp"

using namespace RayTracer;

DirectionalLight::DirectionalLight() : ALight(Math::Vector3D(0, 0, 0)), intensity(0.0), Direction(0,0,0)
{
}

DirectionalLight::DirectionalLight(double newIntensity, Math::Vector3D newColor, Math::Vector3D newDirection)
    : ALight(newColor), intensity(newIntensity), Direction(newDirection)
{
}

DirectionalLight::~DirectionalLight() = default;
