/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** entrypoint
*/

#include "Cone.hpp"
#include <string>

extern "C" RayTracer::IPrimitive *MyEntryPoint(const std::string &)
{
    return new RayTracer::Cone();
}

extern "C" RayTracer::IPrimitive *createCone(double ax, double ay, double az, double angle, double height, double rx, double ry, double rz, double r, double g, double b)
{
    return new RayTracer::Cone(Math::Point3D(ax, ay, az), angle, height, Math::Vector3D(r, g, b), rx, ry, rz);
}
