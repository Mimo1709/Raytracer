/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** entrypoint
*/

#include "Tanglecube.hpp"
#include <string>

extern "C" RayTracer::IPrimitive *MyEntryPoint(const std::string &)
{
    return new RayTracer::Tanglecube();
}

extern "C" RayTracer::IPrimitive *createTanglecube(double cx, double cy, double cz, double scale, double r, double g, double b)
{
    return new RayTracer::Tanglecube(
        Math::Point3D(cx, cy, cz),
        scale,
        Math::Vector3D(r, g, b)
    );
}
