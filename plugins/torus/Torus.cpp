/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Torus.cpp
*/

#include "Torus.hpp"
#include <cmath>
#include <algorithm>
#include <limits>

using namespace RayTracer;

Torus::Torus()
    : APrimitive(Math::Vector3D(1.0, 0.5, 0.0))
    , center(0, 0, 0)
    , majorRadius(2.0)
    , minorRadius(0.5)
{
}

Torus::Torus(const Math::Point3D& c, double majR, double minR, const Math::Vector3D& color)
    : APrimitive(color)
    , center(c)
    , majorRadius(majR)
    , minorRadius(minR)
{
}

Torus::~Torus() = default;

bool Torus::hits(Ray &r)
{
    // Ray: P(t) = O + t*D where O = origin, D = direction
    // Torus: (|P.xy| - R)^2 + P.z^2 = r^2  (torus around Y axis)
    // Rewrite: (sqrt(x^2 + z^2) - R)^2 + y^2 = r^2
    
    Math::Vector3D O = r.origin - center;
    Math::Vector3D D = r.direction;
    
    double R = majorRadius;  // major radius
    double r_sq = minorRadius * minorRadius;  // minor radius squared
    
    // Coefficients for quartic equation
    // Substitute parametric ray into torus implicit equation
    
    double Dx2 = D.x * D.x;
    double Dy2 = D.y * D.y;
    double Dz2 = D.z * D.z;
    double Ox2 = O.x * O.x;
    double Oy2 = O.y * O.y;
    double Oz2 = O.z * O.z;
    
    double DxOx = D.x * O.x;
    double DyOy = D.y * O.y;
    double DzOz = D.z * O.z;
    
    double sum_D2 = Dx2 + Dy2 + Dz2;
    double sum_O2 = Ox2 + Oy2 + Oz2;
    double DdotO = DxOx + DyOy + DzOz;
    
    // Horizontal components (x-z plane)
    double Dh2 = Dx2 + Dz2;
    double Oh2 = Ox2 + Oz2;
    double DhOh = DxOx + DzOz;
    
    // Quartic coefficients: a*t^4 + b*t^3 + c*t^2 + d*t + e = 0
    double a = Dh2 * Dh2;
    double b = 4.0 * Dh2 * DhOh;
    double c = 2.0 * Dh2 * (Oh2 - R*R) + 4.0 * DhOh * DhOh + 4.0 * Dy2 * Dh2;
    double d = 4.0 * DhOh * (Oh2 - R*R) + 8.0 * Dy2 * DhOh;
    double e = (Oh2 - R*R) * (Oh2 - R*R) + Dy2 * (sum_O2 - R*R - R*R) - 4.0 * Dy2 * r_sq;
    
    // Solve quartic numerically
    double minT = std::numeric_limits<double>::infinity();
    const int SAMPLES = 200;
    const double T_MIN = 0.001, T_MAX = 100000.0;
    
    for (int i = 0; i < SAMPLES - 1; ++i) {
        double ta = T_MIN + (T_MAX - T_MIN) * i / (SAMPLES - 1.0);
        double tb = T_MIN + (T_MAX - T_MIN) * (i + 1) / (SAMPLES - 1.0);
        
        // Evaluate quartic at ta and tb
        double fa = a*ta*ta*ta*ta + b*ta*ta*ta + c*ta*ta + d*ta + e;
        double fb = a*tb*tb*tb*tb + b*tb*tb*tb + c*tb*tb + d*tb + e;
        
        // Check for sign change
        if (fa * fb < 0.0) {
            // Bisection to find root
            double left = ta, right = tb;
            double f_left = fa;
            
            for (int iter = 0; iter < 30; ++iter) {
                double mid = (left + right) * 0.5;
                double f_mid = a*mid*mid*mid*mid + b*mid*mid*mid + c*mid*mid + d*mid + e;
                
                if (f_mid * f_left < 0.0)
                    right = mid;
                else {
                    left = mid;
                    f_left = f_mid;
                }
            }
            
            double t_hit = (left + right) * 0.5;
            if (t_hit > 1e-4 && t_hit < minT) {
                minT = t_hit;
            }
        }
    }
    
    if (minT == std::numeric_limits<double>::infinity())
        return false;
    
    Math::Point3D hitPoint = r.origin + r.direction * minT;
    r.t = minT;
    r.hitNormal = getNormal(hitPoint).normalize();
    return true;
}

Math::Vector3D Torus::getNormal(Math::Point3D pt3d)
{
    Math::Vector3D p = pt3d - center;
    
    double distance_xy = std::sqrt(p.x * p.x + p.z * p.z);
    
    if (distance_xy < 1e-6) {
        // Degenerate case: point on the axis
        return Math::Vector3D(1, 0, 0);
    }
    
    // Gradient of the torus implicit function
    double coeff = 2.0 * (distance_xy - majorRadius) / distance_xy;
    Math::Vector3D normal(
        coeff * p.x,
        2.0 * p.y,
        coeff * p.z
    );
    
    return normal.normalize();
}

std::pair<double, double> Torus::getUV(Math::Point3D point) const
{
    Math::Vector3D p = point - center;
    
    double theta = std::atan2(p.z, p.x);
    double distXZ = std::sqrt(p.x * p.x + p.z * p.z);
    double phi = std::atan2(p.y, distXZ - majorRadius);
    
    double u = (theta + M_PI) / (2.0 * M_PI);
    double v = (phi + M_PI) / (2.0 * M_PI);
    
    return {u, v};
}

RayTracer::AABB Torus::getBounds() const
{
    double maxDist = majorRadius + minorRadius;
    Math::Point3D minBound(center.x - maxDist, center.y - minorRadius, center.z - maxDist);
    Math::Point3D maxBound(center.x + maxDist, center.y + minorRadius, center.z + maxDist);
    return RayTracer::AABB(minBound, maxBound);
}
