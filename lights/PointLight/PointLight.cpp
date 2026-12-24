/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** PointLight
*/

#include "PointLight.hpp"

using namespace RayTracer;

PointLight::PointLight() : ALight(Math::Vector3D(0, 0, 0)), intensity(0.0), Position(0, 0, 0)
{
}

PointLight::PointLight(double newIntensity, Math::Vector3D newColor, Math::Point3D newPosition)
    : ALight(newColor), intensity(newIntensity), Position(newPosition)
{
}

PointLight::~PointLight() = default;

Math::Vector3D PointLight::getDir()
{
    return Math::Vector3D(Position.x, Position.y, Position.z);
}

double PointLight::getIntensity()
{
    return intensity;
}

Math::Point3D PointLight::getPosition() const
{
    return Position;
}
