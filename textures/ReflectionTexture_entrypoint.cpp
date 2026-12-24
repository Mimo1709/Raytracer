/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** entrypoint for ReflectionTexture
*/

#include "ReflectionTexture.hpp"

extern "C" RayTracer::ITexture *MyEntryPoint(const std::string &)
{
    return new RayTracer::ReflectionTexture();
}

extern "C" RayTracer::ITexture* createReflectionTexture(double reflectivity)
{
    return new RayTracer::ReflectionTexture(reflectivity);
}

extern "C" RayTracer::ITexture* createReflectionTextureWithColor(double r, double g, double b, double reflectivity)
{
    return new RayTracer::ReflectionTexture(Math::Vector3D(r, g, b), reflectivity);
}
