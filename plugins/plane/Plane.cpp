/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Plane
*/

#include "Plane.hpp"
#include <cmath>

using namespace RayTracer;

Plane::Plane()
    : APrimitive(Math::Vector3D(0.0, 0.0, 1.0)), axis('Z'), position(0.0)
{}

Plane::Plane(char axis, double position, const Math::Vector3D& color)
    : APrimitive(color), axis(axis), position(position)
{}

Plane::~Plane() = default;

bool Plane::hits(Ray& r)
{
    double t = 0.0;

    if (axis == 'X') {
        if (std::fabs(r.direction.x) < 1e-6)
            return false;
        t = (position - r.origin.x) / r.direction.x;
    } else if (axis == 'Y') {
        if (std::fabs(r.direction.y) < 1e-6)
            return false;
        t = (position - r.origin.y) / r.direction.y;
    } else {
        if (std::fabs(r.direction.z) < 1e-6)
            return false;
        t = (position - r.origin.z) / r.direction.z;
    }

    r.t = t;
    if (axis == 'X')
        r.hitNormal = Math::Vector3D(1.0, 0.0, 0.0);
    else if (axis == 'Y')
        r.hitNormal = Math::Vector3D(0.0, 1.0, 0.0);
    else
        r.hitNormal = Math::Vector3D(0.0, 0.0, 1.0);
    return t > 0;
}

Math::Vector3D Plane::getNormal(Math::Point3D pt3d)
{
    (void)pt3d;

    if (axis == 'X')
        return Math::Vector3D(1.0, 0.0, 0.0);
    if (axis == 'Y')
        return Math::Vector3D(0.0, 1.0, 0.0);
    return Math::Vector3D(0.0, 0.0, 1.0);
}

std::pair<double, double> Plane::getUV(Math::Point3D point) const
{
    double u, v;

    if (axis == 'X') {
        u = std::fmod(point.y / 10.0, 1.0);
        v = std::fmod(point.z / 10.0, 1.0);
    } else if (axis == 'Y') {
        u = std::fmod(point.x / 10.0, 1.0);
        v = std::fmod(point.z / 10.0, 1.0);
    } else {
        u = std::fmod(point.x / 10.0, 1.0);
        v = std::fmod(point.y / 10.0, 1.0);
    }

    if (u < 0)
        u += 1.0;
    if (v < 0)
        v += 1.0;

    return {u, v};
}

RayTracer::AABB Plane::getBounds() const
{
    const double PLANE_EXTENT = 10000.0;  // Large extent for infinite plane
    
    if (axis == 'X') {
        return RayTracer::AABB(
            Math::Point3D(position - 1.0, -PLANE_EXTENT, -PLANE_EXTENT),
            Math::Point3D(position + 1.0, PLANE_EXTENT, PLANE_EXTENT)
        );
    } else if (axis == 'Y') {
        return RayTracer::AABB(
            Math::Point3D(-PLANE_EXTENT, position - 1.0, -PLANE_EXTENT),
            Math::Point3D(PLANE_EXTENT, position + 1.0, PLANE_EXTENT)
        );
    } else {  // Z axis
        return RayTracer::AABB(
            Math::Point3D(-PLANE_EXTENT, -PLANE_EXTENT, position - 1.0),
            Math::Point3D(PLANE_EXTENT, PLANE_EXTENT, position + 1.0)
        );
    }
}
