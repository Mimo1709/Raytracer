/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** AmbientOcclusion – optimized
*/

#include "AmbientOcclusion.hpp"
#include "BVH.hpp"
#include <cmath>
#include <random>

namespace RayTracer {

// ── Thread-local RNG (no contention between threads, no rand() lock) ─────────
static thread_local std::mt19937 rng(std::random_device{}());
static thread_local std::uniform_real_distribution<double> dist(0.0, 1.0);

// ── Cosine-weighted sample in the hemisphere around (0,0,1) ──────────────────
// Uses Malley's method: sample disk then project up.
// Cosine-weighted = more samples near the normal = better quality per sample.
static Math::Vector3D cosineSampleHemisphere(double r1, double r2)
{
    double r   = std::sqrt(r1);
    double phi = 2.0 * M_PI * r2;
    double x   = r * std::cos(phi);
    double y   = r * std::sin(phi);
    double z   = std::sqrt(std::max(0.0, 1.0 - r1));
    return Math::Vector3D(x, y, z);
}

// ── Build an orthonormal basis around the normal ──────────────────────────────
static void buildONB(const Math::Vector3D& n,
                     Math::Vector3D& tangent,
                     Math::Vector3D& bitangent)
{
    if (n.z < -0.9999999) {
        tangent   = Math::Vector3D(0.0, -1.0, 0.0);
        bitangent = Math::Vector3D(-1.0, 0.0, 0.0);
        return;
    }
    double a  = 1.0 / (1.0 + n.z);
    double b  = -n.x * n.y * a;
    tangent   = Math::Vector3D(1.0 - n.x * n.x * a, b, -n.x).normalize();
    bitangent = Math::Vector3D(b, 1.0 - n.y * n.y * a, -n.y).normalize();
}

// ── Main function ─────────────────────────────────────────────────────────────
double computeAO(
    const Math::Point3D&                       hitPoint,
    const Math::Vector3D&                      normal,
    const RayTracer::IPrimitive*               self,
    const std::vector<RayTracer::IPrimitive*>& primitives,
    int    numSamples,
    double maxDistance)
{
    Math::Vector3D tangent, bitangent;
    buildONB(normal, tangent, bitangent);

    Math::Point3D origin = hitPoint + (normal * 1e-4);

    int    blocked  = 0;
    int    sqrtN    = std::max(1, static_cast<int>(std::sqrt(static_cast<double>(numSamples))));
    double invSqrtN = 1.0 / static_cast<double>(sqrtN);

    // ── Stratified sampling grid (sqrtN x sqrtN cells) ───────────────────────
    for (int sy = 0; sy < sqrtN; ++sy) {
        for (int sx = 0; sx < sqrtN; ++sx) {
            double r1 = (static_cast<double>(sy) + dist(rng)) * invSqrtN;
            double r2 = (static_cast<double>(sx) + dist(rng)) * invSqrtN;

            Math::Vector3D local = cosineSampleHemisphere(r1, r2);

            // Rotate to world space
            Math::Vector3D dir(
                local.x * tangent.x + local.y * bitangent.x + local.z * normal.x,
                local.x * tangent.y + local.y * bitangent.y + local.z * normal.y,
                local.x * tangent.z + local.y * bitangent.z + local.z * normal.z
            );

            RayTracer::Ray aoRay;
            aoRay.origin    = origin;
            aoRay.direction = dir.normalize();

            for (auto* primitive : primitives) {
                if (!primitive || primitive == self)
                    continue;
                if (primitive->hits(aoRay)) {
                    double t = aoRay.t;
                    if (t > 1e-4 && t < maxDistance) {
                        ++blocked;
                        break;
                    }
                }
            }
        }
    }

    int totalSamples = sqrtN * sqrtN;
    return 1.0 - (static_cast<double>(blocked) / static_cast<double>(totalSamples));
}

// ── BVH-accelerated version ───────────────────────────────────────────────────
double computeAO(
    const Math::Point3D&          hitPoint,
    const Math::Vector3D&         normal,
    const RayTracer::IPrimitive*  self,
    const RayTracer::BVH&         bvh,
    int    numSamples,
    double maxDistance)
{
    Math::Vector3D tangent, bitangent;
    buildONB(normal, tangent, bitangent);

    Math::Point3D origin = hitPoint + (normal * 1e-4);

    int    blocked  = 0;
    int    sqrtN    = std::max(1, static_cast<int>(std::sqrt(static_cast<double>(numSamples))));
    double invSqrtN = 1.0 / static_cast<double>(sqrtN);

    // ── Stratified sampling grid (sqrtN x sqrtN cells) ───────────────────────
    for (int sy = 0; sy < sqrtN; ++sy) {
        for (int sx = 0; sx < sqrtN; ++sx) {
            double r1 = (static_cast<double>(sy) + dist(rng)) * invSqrtN;
            double r2 = (static_cast<double>(sx) + dist(rng)) * invSqrtN;

            Math::Vector3D local = cosineSampleHemisphere(r1, r2);

            // Rotate to world space
            Math::Vector3D dir(
                local.x * tangent.x + local.y * bitangent.x + local.z * normal.x,
                local.x * tangent.y + local.y * bitangent.y + local.z * normal.y,
                local.x * tangent.z + local.y * bitangent.z + local.z * normal.z
            );

            RayTracer::Ray aoRay;
            aoRay.origin    = origin;
            aoRay.direction = dir.normalize();

            // Use BVH for intersection test
            if (bvh.rayHitsAny(aoRay, const_cast<RayTracer::IPrimitive*>(self), maxDistance)) {
                ++blocked;
            }
        }
    }

    int totalSamples = sqrtN * sqrtN;
    return 1.0 - (static_cast<double>(blocked) / static_cast<double>(totalSamples));
}

} // namespace RayTracer
