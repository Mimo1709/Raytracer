/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Mandelbulb
*/

#include "Mandelbulb.hpp"
#include <cmath>
#include <algorithm>

namespace RayTracer {

Mandelbulb::Mandelbulb(Math::Point3D center, double scale, Math::Vector3D color, int power, int maxIter)
    : APrimitive(color)
    , _center(center), _scale(scale)
    , _power(power), _maxIter(maxIter)
{}

// ── Estimateur de distance (DE) ──────────────────────────────────────────────
// Formule : z → z^n + c  en coordonnées sphériques 3D.
// Retourne la distance estimée à la surface du fractal depuis pos.
double Mandelbulb::_DE(const Math::Vector3D& pos) const
{
    Math::Vector3D z = pos;
    double dr = 1.0;
    double r = 0.0;
    double n = static_cast<double>(_power);

    for (int i = 0; i < _maxIter; ++i) {
        r = std::sqrt(z.x*z.x + z.y*z.y + z.z*z.z);
        if (r > 2.0)
            break;   // échappement → point extérieur

        // Passage en coordonnées sphériques
        double theta = std::acos(std::clamp(z.z / r, -1.0, 1.0));
        double phi = std::atan2(z.y, z.x);

        // Dérivée (pour l'estimateur)
        dr = std::pow(r, n - 1.0) * n * dr + 1.0;

        // Élévation à la puissance n
        double zr = std::pow(r, n);
        theta *= n;
        phi *= n;

        // Retour en cartésien + c (= pos de départ)
        z.x = zr * std::sin(theta) * std::cos(phi) + pos.x;
        z.y = zr * std::sin(theta) * std::sin(phi) + pos.y;
        z.z = zr * std::cos(theta) + pos.z;
    }

    // Distance estimée = 0.5 * log(r) * r / |dr|
    if (r < 1e-8)
        return 0.0;
    return 0.5 * std::log(r) * r / dr;
}

// ── Gradient par différences finies → normale de surface ─────────────────────
Math::Vector3D Mandelbulb::_gradient(const Math::Vector3D& pos) const
{
    const double eps = 0.0005;
    double nx = _DE({pos.x+eps, pos.y, pos.z}) - _DE({pos.x-eps, pos.y, pos.z});
    double ny = _DE({pos.x, pos.y+eps, pos.z}) - _DE({pos.x, pos.y-eps, pos.z});
    double nz = _DE({pos.x, pos.y, pos.z+eps}) - _DE({pos.x, pos.y, pos.z-eps});

    double len = std::sqrt(nx*nx + ny*ny + nz*nz);
    if (len < 1e-8)
        return {0.0, 0.0, 1.0};
    return {nx/len, ny/len, nz/len};
}

// ── Ray marching ──────────────────────────────────────────────────────────────
bool Mandelbulb::hits(Ray& r)
{
    // Transforme le rayon dans l'espace local normalisé
    Math::Vector3D orig = {
        (r.origin.x - _center.x) / _scale,
        (r.origin.y - _center.y) / _scale,
        (r.origin.z - _center.z) / _scale
    };
    double dl = std::sqrt(r.direction.x*r.direction.x + r.direction.y*r.direction.y + r.direction.z*r.direction.z);
    Math::Vector3D dir = {r.direction.x/dl, r.direction.y/dl, r.direction.z/dl};

    double t = 0.0;
    const double maxDist = 10.0; // distance max dans l'espace local
    const double epsilon = 0.0002; // seuil de surface
    const int steps = 256; // max itérations ray march

    for (int i = 0; i < steps; ++i) {
        Math::Vector3D pos = {
            orig.x + dir.x * t,
            orig.y + dir.y * t,
            orig.z + dir.z * t
        };

        double d = _DE(pos);

        if (d < epsilon) {
            // Convertit t dans l'espace monde
            r.t = t * _scale;
            r.hitNormal = _gradient(pos);
            return true;
        }

        t += d;
        if (t > maxDist)
            return false;
    }
    return false;
}

// ── Normale (appelée depuis l'extérieur) ─────────────────────────────────────
Math::Vector3D Mandelbulb::getNormal(Math::Point3D pt)
{
    Math::Vector3D local = {
        (pt.x - _center.x) / _scale,
        (pt.y - _center.y) / _scale,
        (pt.z - _center.z) / _scale
    };
    return _gradient(local);
}

// ── UV (mapping sphérique) ───────────────────────────────────────────────────
std::pair<double, double> Mandelbulb::getUV(Math::Point3D point) const
{
    Math::Vector3D local = {
        (point.x - _center.x) / _scale,
        (point.y - _center.y) / _scale,
        (point.z - _center.z) / _scale
    };
    double r = std::sqrt(local.x*local.x + local.y*local.y + local.z*local.z);
    double theta = std::acos(std::clamp(local.z / r, -1.0, 1.0));
    double phi = std::atan2(local.y, local.x);

    return { (phi + M_PI) / (2.0 * M_PI), theta / M_PI };
}

// ── Bounding box ─────────────────────────────────────────────────────────────
AABB Mandelbulb::getBounds() const
{
    // Le Mandelbulb tient dans une sphère de rayon ≈ 1.2 en espace local
    double s = _scale * 1.3;
    return AABB(
        Math::Point3D(_center.x - s, _center.y - s, _center.z - s),
        Math::Point3D(_center.x + s, _center.y + s, _center.z + s)
    );
}

} // namespace RayTracer