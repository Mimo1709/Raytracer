/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** entrypoint
*/

#include <string>
#include "Cylinder.hpp"

extern "C" RayTracer::IPrimitive *MyEntryPoint(const std::string &)
{
    return new RayTracer::Cylinder();
}

extern "C" RayTracer::IPrimitive *createCylinder(double cx, double cy, double cz, double radius, double height, double rx, double ry, double rz, double r, double g, double b)
{
    return new RayTracer::Cylinder(Math::Point3D(cx, cy, cz), radius, height, Math::Vector3D(r, g, b), rx, ry, rz);
}
