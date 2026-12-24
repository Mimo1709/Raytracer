/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Ray
*/

#include "../../include/RayTracer/Ray.hpp"

using namespace RayTracer;

Ray::Ray()
    : origin(), direction()
{
}

Ray::Ray(const Math::Point3D &origin, const Math::Vector3D &direction)
    : origin(origin), direction(direction)
{
}

Math::Point3D Ray::at(double t) const
{
    return origin + (direction * t);
}

void Ray::normalize()
{
    direction = direction.normalize();
}
