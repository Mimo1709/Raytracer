/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Cone
*/

#include "../../include/Math/Vector3D.hpp"
#include "Cone.hpp"
#include <cmath>
#include <limits>
#include <algorithm>

using namespace RayTracer;

static double deg2rad(double deg)
{
    return deg * 3.14159265358979323846 / 180.0;
}

static Math::Vector3D rotateVec(const Math::Vector3D& v, double rx, double ry, double rz)
{
    double x = v.x, y = v.y, z = v.z;
    double cx = cos(deg2rad(rx)), sx = sin(deg2rad(rx));
    double y1 = y * cx - z * sx;
    double z1 = y * sx + z * cx;

    y = y1; z = z1;

    double cy = cos(deg2rad(ry)), sy = sin(deg2rad(ry));
    double x1 = x * cy + z * sy;
    double z2 = -x * sy + z * cy;

    x = x1; z = z2;

    double cz = cos(deg2rad(rz)), sz = sin(deg2rad(rz));
    double x2 = x * cz - y * sz;
    double y2 = x * sz + y * cz;
    return Math::Vector3D(x2, y2, z);
}

static Math::Vector3D invRotateVec(const Math::Vector3D& v, double rx, double ry, double rz)
{
    double x = v.x, y = v.y, z = v.z;
    double cz = cos(deg2rad(-rz)), sz = sin(deg2rad(-rz));
    double x1 = x * cz - y * sz;
    double y1 = x * sz + y * cz;

    x = x1; y = y1;

    double cy = cos(deg2rad(-ry)), sy = sin(deg2rad(-ry));
    double x2 = x * cy + z * sy;
    double z1 = -x * sy + z * cy;

    x = x2; z = z1;

    double cx = cos(deg2rad(-rx)), sx = sin(deg2rad(-rx));
    double y2 = y * cx - z * sx;
    double z2 = y * sx + z * cx;
    y = y2; z = z2;
    return Math::Vector3D(x, y, z);
}

Cone::Cone()
    : APrimitive(Math::Vector3D(1.0, 1.0, 0.0)), angle(0.5), height(2.0), apex(0, 0, 0), rx(0), ry(0), rz(0)
{
}

Cone::Cone(const Math::Point3D& a, double ang, double h, const Math::Vector3D& color, double rx_, double ry_, double rz_)
    : APrimitive(color), angle(ang), height(h), apex(a), rx(rx_), ry(ry_), rz(rz_)
{
}

Cone::~Cone() = default;

bool Cone::hits(Ray &r)
{
    Math::Vector3D ro = r.origin - apex;
    ro = invRotateVec(ro, rx, ry, rz);
    Math::Vector3D rd = invRotateVec(r.direction, rx, ry, rz);

    double k = std::tan(angle);
    double k2 = k * k;
    double closest_t = std::numeric_limits<double>::infinity();
    bool hit = false;

    double a = rd.x * rd.x + rd.y * rd.y - k2 * rd.z * rd.z;
    double b = 2.0 * (ro.x * rd.x + ro.y * rd.y - k2 * ro.z * rd.z);
    double c = ro.x * ro.x + ro.y * ro.y - k2 * ro.z * ro.z;

    double discrim = b * b - 4.0 * a * c;
    if (discrim >= 0.0) {
        double t_cone = (-b - std::sqrt(discrim)) / (2.0 * a);
        if (t_cone > 0.0) {
            double z = ro.z + t_cone * rd.z;
            if (z <= 0 && z >= -height) {
                closest_t = t_cone;
                hit = true;
            }
        }
    }

    if (std::abs(rd.z) > 1e-6) {
        double t_base = (-height - ro.z) / rd.z;
        if (t_base > 0.0 && t_base < closest_t) {
            double x = ro.x + t_base * rd.x;
            double y = ro.y + t_base * rd.y;
            double radius_base = k * height;
            if (x * x + y * y <= radius_base * radius_base + 1e-6) {
                closest_t = t_base;
                hit = true;
            }
        }
    }

    if (hit) {
        r.t = closest_t;
        r.hitNormal = getNormal(r.at(closest_t));
        return true;
    }
    return false;
}

Math::Vector3D Cone::getNormal(Math::Point3D pt3d)
{
    Math::Vector3D local = pt3d - apex;
    local = invRotateVec(local, rx, ry, rz);

    double k = std::tan(angle);
    double k2 = k * k;
    double eps = 0.1;

    Math::Vector3D normalLocal;
    if (std::abs(local.z + height) < eps) {
        normalLocal = Math::Vector3D(0, 0, -1);
    } else {
        normalLocal = Math::Vector3D(local.x, local.y, -k2 * local.z).normalize();
    }

    Math::Vector3D normalWorld = rotateVec(normalLocal, rx, ry, rz);
    return normalWorld.normalize();
}

std::pair<double, double> Cone::getUV(Math::Point3D point) const
{
    Math::Vector3D local_point = point - apex;
    local_point = invRotateVec(local_point, rx, ry, rz);

    double u = 0.5 + std::atan2(local_point.y, local_point.x) / (2.0 * M_PI);
    double v = -local_point.z / height;

    if (u < 0)
        u += 1.0;
    v = std::max(0.0, std::min(1.0, v));

    return {u, v};
}

RayTracer::AABB Cone::getBounds() const
{
    // The cone goes from its apex to the center of its base
    double r = height * std::tan(angle);
    Math::Point3D base = apex + rotateVec(Math::Vector3D(0, 0, -height), rx, ry, rz);

    RayTracer::AABB bounds;
    bounds.expand(apex);
    bounds.expand(Math::Point3D(base.x - r, base.y - r, base.z - r));
    bounds.expand(Math::Point3D(base.x + r, base.y + r, base.z + r));
    return bounds;
}
