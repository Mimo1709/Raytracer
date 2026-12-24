/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Triangle
*/

#include "Triangle.hpp"
#include <cmath>
#include <algorithm>
#include <limits>

using namespace RayTracer;

Triangle::Triangle()
    : APrimitive(Math::Vector3D(1.0, 1.0, 1.0)), pointA(0, 0, 0), pointB(1, 0, 0), pointC(0, 1, 0), normal(0, 0, 1)
{
}

Triangle::Triangle(const Math::Point3D& a, const Math::Point3D& b, const Math::Point3D& c, const Math::Vector3D& color)
    : APrimitive(color), pointA(a), pointB(b), pointC(c)
{
    Math::Vector3D edge1 = b - a;
    Math::Vector3D edge2 = c - a;
    normal = edge1.cross(edge2).normalize();
}

Triangle::~Triangle() = default;

bool Triangle::hits(Ray &r)
{
    const double EPSILON = 1e-8;

    Math::Vector3D edge1 = pointB - pointA;
    Math::Vector3D edge2 = pointC - pointA;
    Math::Vector3D h = r.direction.cross(edge2);
    double a = edge1.dot(h);

    if (std::abs(a) < EPSILON)
        return false;

    double f = 1.0 / a;
    Math::Vector3D s = r.origin - pointA;
    double u = f * s.dot(h);

    if (u < 0.0 || u > 1.0)
        return false;

    Math::Vector3D q = s.cross(edge1);
    double v = f * r.direction.dot(q);

    if (v < 0.0 || u + v > 1.0)
        return false;

    double distance = f * edge2.dot(q);

    if (distance > EPSILON) {
        r.t = distance;
        r.hitNormal = (normal.dot(r.direction) > 0) ? normal * -1.0 : normal;
        return true;
    }

    return false;
}

Math::Vector3D Triangle::getNormal(Math::Point3D)
{
    return normal;
}

std::pair<double, double> Triangle::getUV(Math::Point3D point) const
{
    Math::Vector3D v0 = pointB - pointA;
    Math::Vector3D v1 = pointC - pointA;
    Math::Vector3D v2 = point - pointA;

    double dot00 = v0.dot(v0);
    double dot01 = v0.dot(v1);
    double dot02 = v0.dot(v2);
    double dot11 = v1.dot(v1);
    double dot12 = v1.dot(v2);

    double invDenom = 1.0 / (dot00 * dot11 - dot01 * dot01);
    double u = (dot11 * dot02 - dot01 * dot12) * invDenom;
    double v = (dot00 * dot12 - dot01 * dot02) * invDenom;

    return {u, v};
}

RayTracer::AABB Triangle::getBounds() const
{
    RayTracer::AABB bounds;
    bounds.expand(pointA);
    bounds.expand(pointB);
    bounds.expand(pointC);
    return bounds;
}