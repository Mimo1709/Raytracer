/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** AABB Implementation
*/

#include "../../include/RayTracer/AABB.hpp"
#include "../../include/RayTracer/Ray.hpp"
#include <cmath>
#include <limits>

using namespace RayTracer;

AABB::AABB()
    : min(std::numeric_limits<double>::max(), std::numeric_limits<double>::max(), std::numeric_limits<double>::max()),
      max(-std::numeric_limits<double>::max(), -std::numeric_limits<double>::max(), -std::numeric_limits<double>::max())
{
}

AABB::AABB(const Math::Point3D& min, const Math::Point3D& max)
    : min(min), max(max)
{
}

void AABB::expand(const AABB& other)
{
    if (other.min.x < min.x) min.x = other.min.x;
    if (other.min.y < min.y) min.y = other.min.y;
    if (other.min.z < min.z) min.z = other.min.z;
    if (other.max.x > max.x) max.x = other.max.x;
    if (other.max.y > max.y) max.y = other.max.y;
    if (other.max.z > max.z) max.z = other.max.z;
}

void AABB::expand(const Math::Point3D& point)
{
    if (point.x < min.x) min.x = point.x;
    if (point.y < min.y) min.y = point.y;
    if (point.z < min.z) min.z = point.z;
    if (point.x > max.x) max.x = point.x;
    if (point.y > max.y) max.y = point.y;
    if (point.z > max.z) max.z = point.z;
}

Math::Point3D AABB::center() const
{
    return Math::Point3D(
        (min.x + max.x) / 2.0,
        (min.y + max.y) / 2.0,
        (min.z + max.z) / 2.0
    );
}

double AABB::surfaceArea() const
{
    double dx = max.x - min.x;
    double dy = max.y - min.y;
    double dz = max.z - min.z;
    return 2.0 * (dx * dy + dy * dz + dz * dx);
}

bool AABB::rayIntersects(const Ray& ray) const
{
    const double epsilon = 1e-8;
    
    double tmin = std::numeric_limits<double>::lowest();
    double tmax = std::numeric_limits<double>::max();

    for (int i = 0; i < 3; ++i) {
        double origin_val = (i == 0) ? ray.origin.x : (i == 1) ? ray.origin.y : ray.origin.z;
        double dir_val = (i == 0) ? ray.direction.x : (i == 1) ? ray.direction.y : ray.direction.z;
        double min_val = (i == 0) ? min.x : (i == 1) ? min.y : min.z;
        double max_val = (i == 0) ? max.x : (i == 1) ? max.y : max.z;

        if (std::abs(dir_val) < epsilon) {
            if (origin_val < min_val || origin_val > max_val)
                return false;
        } else {
            double t1 = (min_val - origin_val) / dir_val;
            double t2 = (max_val - origin_val) / dir_val;

            if (t1 > t2)
                std::swap(t1, t2);

            if (t1 > tmin)
                tmin = t1;
            if (t2 < tmax)
                tmax = t2;

            if (tmin > tmax)
                return false;
        }
    }

    return true;
}

int AABB::longestAxis() const
{
    double dx = max.x - min.x;
    double dy = max.y - min.y;
    double dz = max.z - min.z;

    if (dx > dy && dx > dz)
        return 0;  // x-axis
    else if (dy > dz)
        return 1;  // y-axis
    else
        return 2;  // z-axis
}
