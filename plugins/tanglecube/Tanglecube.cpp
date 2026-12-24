/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Tanglecube - A quartic surface
*/

#include "Tanglecube.hpp"
#include <cmath>
#include <algorithm>
#include <limits>

using namespace RayTracer;

Tanglecube::Tanglecube()
    : APrimitive(Math::Vector3D(1.0, 1.0, 1.0)),
      center(0, 0, 0),
      scale(1.0)
{
}

Tanglecube::Tanglecube(const Math::Point3D& center, double scale, const Math::Vector3D& color)
    : APrimitive(color),
      center(center),
      scale(scale)
{
}

Tanglecube::~Tanglecube() = default;

double Tanglecube::implicitFunction(const Math::Point3D& p) const
{
    // Translate point to local coordinates centered at tanglecube center
    double x = (p.x - center.x) / scale;
    double y = (p.y - center.y) / scale;
    double z = (p.z - center.z) / scale;

    // Implicit equation: x^4 - 5x^2 + y^4 - 5y^2 + z^4 - 5z^2 + 11.8 = 0
    double x2 = x * x;
    double y2 = y * y;
    double z2 = z * z;
    
    return x2*x2 - 5*x2 + y2*y2 - 5*y2 + z2*z2 - 5*z2 + 11.8;
}

Math::Vector3D Tanglecube::implicitGradient(const Math::Point3D& p) const
{
    // Gradient of f(x,y,z) = x^4 - 5x^2 + y^4 - 5y^2 + z^4 - 5z^2 + 11.8
    // df/dx = 4x^3 - 10x
    // df/dy = 4y^3 - 10y
    // df/dz = 4z^3 - 10z
    
    double x = (p.x - center.x) / scale;
    double y = (p.y - center.y) / scale;
    double z = (p.z - center.z) / scale;

    double dx = 4*x*x*x - 10*x;
    double dy = 4*y*y*y - 10*y;
    double dz = 4*z*z*z - 10*z;

    // Scale back to world coordinates
    return Math::Vector3D(dx / scale, dy / scale, dz / scale).normalize();
}

bool Tanglecube::hits(Ray &r)
{
    // For now, implement as a simple sphere to test the framework
    // We'll add the quartic surface later once this works
    
    const double EPSILON = 1e-8;
    const double MAX_DISTANCE = 1e6;
    
    Math::Vector3D oc = r.origin - center;
    double a = r.direction.dot(r.direction);
    double b = 2.0 * oc.dot(r.direction);
    double c = oc.dot(oc) - scale * scale;
    double discriminant = b*b - 4*a*c;
    
    if (discriminant < 0) {
        return false;
    }
    
    double sqrt_disc = std::sqrt(discriminant);
    double t1 = (-b - sqrt_disc) / (2.0*a);
    double t2 = (-b + sqrt_disc) / (2.0*a);
    
    double t = -1;
    if (t1 > EPSILON) {
        t = t1;
    } else if (t2 > EPSILON) {
        t = t2;
    }
    
    if (t > EPSILON && t < MAX_DISTANCE) {
        r.t = t;
        Math::Point3D hitPoint = r.origin + r.direction * t;
        r.hitNormal = (hitPoint - center).normalize();
        return true;
    }
    
    return false;
}

Math::Vector3D Tanglecube::getNormal(Math::Point3D pt3d)
{
    return implicitGradient(pt3d);
}

std::pair<double, double> Tanglecube::getUV(Math::Point3D point) const
{
    // Simple spherical UV mapping
    double x = (point.x - center.x) / scale;
    double y = (point.y - center.y) / scale;
    double z = (point.z - center.z) / scale;
    
    double u = 0.5 + std::atan2(z, x) / (2.0 * M_PI);
    double v = 0.5 - std::asin(y / std::sqrt(x*x + y*y + z*z)) / M_PI;
    
    return {u, v};
}

RayTracer::AABB Tanglecube::getBounds() const
{
    // Tanglecube bounds: approximate cube around the center
    double extent = scale * 2.0;
    
    return RayTracer::AABB(
        Math::Point3D(center.x - extent, center.y - extent, center.z - extent),
        Math::Point3D(center.x + extent, center.y + extent, center.z + extent)
    );
}
