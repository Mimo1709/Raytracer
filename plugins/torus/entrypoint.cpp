/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Torus plugin entrypoint
*/

#include "Torus.hpp"
#include <string>

extern "C" RayTracer::IPrimitive *MyEntryPoint(const std::string &)
{
    return new RayTracer::Torus();
}

extern "C" RayTracer::IPrimitive *createTorus(double cx, double cy, double cz, double majorRadius, double minorRadius, double r, double g, double b)
{
    return new RayTracer::Torus(
        Math::Point3D(cx, cy, cz),
        majorRadius,
        minorRadius,
        Math::Vector3D(r, g, b)
    );
}
