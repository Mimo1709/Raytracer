/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Sphere
*/

#include "Sphere.hpp"
#include <cmath>

using namespace RayTracer;

Sphere::Sphere()
    : APrimitive(Math::Vector3D(1.0, 0.0, 0.0)), radius(1.0), center(0, 0, 0)
{}

Sphere::Sphere(const Math::Point3D& c, double r, const Math::Vector3D& color)
    : APrimitive(color), radius(r), center(c)
{
}

Sphere::~Sphere() = default;

bool Sphere::hits(Ray &r)
{
    Math::Vector3D oc = r.origin - center;

    double a = r.direction.dot(r.direction);
    double b = 2.0 * oc.dot(r.direction);
    double c = oc.dot(oc) - radius * radius;

    double discrim = b * b - 4.0 * a * c;

    if (discrim < 0)
        return false;

    double t = (-b - std::sqrt(discrim)) / (2.0 * a);

    r.t = t;
    r.hitNormal = (r.at(t) - center).normalize();
    return t > 0;
}

Math::Vector3D Sphere::getNormal(Math::Point3D pt3d)
{
    Math::Vector3D normal = pt3d - center;
    return normal.normalize();
}

std::pair<double, double> Sphere::getUV(Math::Point3D point) const
{
    Math::Vector3D p = (point - center).normalize();

    double u = 0.5 + std::atan2(p.z, p.x) / (2.0 * M_PI);
    double v = 0.5 - std::asin(p.y) / M_PI;

    return {u, v};
}

RayTracer::AABB Sphere::getBounds() const
{
    Math::Point3D minBound(center.x - radius, center.y - radius, center.z - radius);
    Math::Point3D maxBound(center.x + radius, center.y + radius, center.z + radius);
    return RayTracer::AABB(minBound, maxBound);
}
