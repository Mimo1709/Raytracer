/*
** EPITECH PROJECT, 2026
** raytracing [WSL: Ubuntu]
** File description:
** Cylinder
*/

#include "Cylinder.hpp"
#include <cmath>
#include <algorithm>
#include <limits>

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

Cylinder::Cylinder()
    : APrimitive(Math::Vector3D(0.0, 1.0, 1.0)), radius(1.0), height(2.0), center(0, 0, 0), rx(0), ry(0), rz(0)
{
}

Cylinder::Cylinder(const Math::Point3D& c, double r, double h, const Math::Vector3D& color, double rx_, double ry_, double rz_)
    : APrimitive(color), radius(r), height(h), center(c), rx(rx_), ry(ry_), rz(rz_)
{
}

Cylinder::~Cylinder() = default;

bool Cylinder::hits(Ray &r)
{
    Math::Vector3D ro = r.origin - center;
    ro = invRotateVec(ro, rx, ry, rz);
    Math::Vector3D rd = invRotateVec(r.direction, rx, ry, rz);

    double closest_t = std::numeric_limits<double>::infinity();
    bool hit = false;

    double a = rd.x * rd.x + rd.y * rd.y;
    double b = 2.0 * (ro.x * rd.x + ro.y * rd.y);
    double c = ro.x * ro.x + ro.y * ro.y - radius * radius;

    double discrim = b * b - 4.0 * a * c;
    if (discrim >= 0.0) {
        double t_lateral = (-b - std::sqrt(discrim)) / (2.0 * a);
        if (t_lateral > 0.0) {
            double z = ro.z + t_lateral * rd.z;
            if (z >= 0 && z <= height && t_lateral < closest_t) {
                closest_t = t_lateral;
                hit = true;
            }
        }
    }

    if (std::abs(rd.z) > 1e-6) {
        double t_cap = (0 - ro.z) / rd.z;
        if (t_cap > 0.0 && t_cap < closest_t) {
            double x = ro.x + t_cap * rd.x;
            double y = ro.y + t_cap * rd.y;
            if (x * x + y * y <= radius * radius + 1e-6) {
                closest_t = t_cap;
                hit = true;
            }
        }
    }

    if (std::abs(rd.z) > 1e-6) {
        double t_cap = (height - ro.z) / rd.z;
        if (t_cap > 0.0 && t_cap < closest_t) {
            double x = ro.x + t_cap * rd.x;
            double y = ro.y + t_cap * rd.y;
            if (x * x + y * y <= radius * radius + 1e-6) {
                closest_t = t_cap;
                hit = true;
            }
        }
    }

    if (hit) {
        r.t = closest_t;
        r.hitNormal = getNormal(r.at(closest_t));
    }
    return hit;
}

Math::Vector3D Cylinder::getNormal(Math::Point3D pt3d)
{
    Math::Vector3D local = pt3d - center;
    local = invRotateVec(local, rx, ry, rz);

    double eps = 0.1;
    Math::Vector3D normalLocal;

    if (std::abs(local.z) < eps) {
        normalLocal = Math::Vector3D(0, 0, -1);
    } else if (std::abs(local.z - height) < eps) {
        normalLocal = Math::Vector3D(0, 0, 1);
    } else {
        normalLocal = Math::Vector3D(local.x, local.y, 0);
        normalLocal = normalLocal.normalize();
    }

    Math::Vector3D normalWorld = rotateVec(normalLocal, rx, ry, rz);
    return normalWorld.normalize();
}

std::pair<double, double> Cylinder::getUV(Math::Point3D point) const
{
    Math::Vector3D local_point = point - center;
    local_point = invRotateVec(local_point, rx, ry, rz);

    double u = 0.5 + std::atan2(local_point.y, local_point.x) / (2.0 * M_PI);
    double v = local_point.z / height;

    if (u < 0)
        u += 1.0;
    v = std::max(0.0, std::min(1.0, v));

    return {u, v};
}

RayTracer::AABB Cylinder::getBounds() const
{
    // The cylinder goes from center (base) to center + axis * height
    Math::Vector3D axis = rotateVec(Math::Vector3D(0, 0, height), rx, ry, rz);
    Math::Point3D top = center + axis;

    RayTracer::AABB bounds;
    for (const auto& p : {center, top}) {
        bounds.expand(Math::Point3D(p.x - radius, p.y - radius, p.z - radius));
        bounds.expand(Math::Point3D(p.x + radius, p.y + radius, p.z + radius));
    }
    return bounds;
}
