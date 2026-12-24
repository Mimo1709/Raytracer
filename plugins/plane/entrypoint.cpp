/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** entrypoint
*/

#include "Plane.hpp"
#include <string>

extern "C" RayTracer::IPrimitive *MyEntryPoint(const std::string &)
{
    return new RayTracer::Plane();
}

extern "C" RayTracer::IPrimitive *createPlane(char axis, double position, double r, double g, double b)
{
    return new RayTracer::Plane(axis, position, Math::Vector3D(r, g, b));
}
