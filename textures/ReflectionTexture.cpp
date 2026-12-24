/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** ReflectionTexture
*/

#include "ReflectionTexture.hpp"

using namespace RayTracer;

ReflectionTexture::ReflectionTexture(double reflectivity)
    : ATexture(Math::Vector3D(1.0, 1.0, 1.0), Math::Vector3D(0.8, 0.8, 0.8)), _reflectivity(reflectivity)
{
}

ReflectionTexture::ReflectionTexture(const Math::Vector3D& baseColor, double reflectivity)
    : ATexture(baseColor, Math::Vector3D(0.9, 0.9, 0.9)), _reflectivity(reflectivity)
{
}

Math::Vector3D ReflectionTexture::getColor(double /* u */, double /* v */, const Math::Vector3D& point) const
{
    // Create a metallic reflection effect using point coordinates
    // The reflection varies based on the position to simulate environmental reflection
    
    // Use sine waves to create a smooth varying reflection pattern
    double reflection_x = (std::sin(point.x * 0.1) * 0.5 + 0.5) * _reflectivity;
    double reflection_y = (std::sin(point.y * 0.1) * 0.5 + 0.5) * _reflectivity;
    double reflection_z = (std::sin(point.z * 0.1) * 0.5 + 0.5) * _reflectivity;
    
    // Blend base color with reflection based on reflectivity
    Math::Vector3D baseReflection(reflection_x, reflection_y, reflection_z);
    Math::Vector3D result = _colorA * (1.0 - _reflectivity) + baseReflection * _reflectivity;
    
    return result;
}
