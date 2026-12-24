/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** entrypoint
*/

#include <string>
#include "Sphere.hpp"

extern "C" RayTracer::IPrimitive *MyEntryPoint(const std::string &)
{
    return new RayTracer::Sphere();
}

extern "C" RayTracer::IPrimitive *createSphere(double x, double y, double z, double radius, double r, double g, double b)
{
    return new RayTracer::Sphere(Math::Point3D(x, y, z), radius, Math::Vector3D(r, g, b));
}
