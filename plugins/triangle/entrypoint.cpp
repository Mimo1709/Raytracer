/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** entrypoint
*/

#include "Triangle.hpp"
#include <string>

extern "C" RayTracer::IPrimitive *MyEntryPoint(const std::string &)
{
    return new RayTracer::Triangle();
}

extern "C" RayTracer::IPrimitive *createTriangle(double ax, double ay, double az, double bx, double by, double bz, double cx, double cy, double cz, double r, double g, double b)
{
    return new RayTracer::Triangle(
        Math::Point3D(ax, ay, az),
        Math::Point3D(bx, by, bz),
        Math::Point3D(cx, cy, cz),
        Math::Vector3D(r, g, b)
    );
}
