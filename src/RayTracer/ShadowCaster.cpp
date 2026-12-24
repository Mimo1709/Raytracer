/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** ShadowCaster
*/

#include "../../include/RayTracer/ShadowCaster.hpp"
#include "../../include/RayTracer/BVH.hpp"

namespace RayTracer {

    bool isInShadow(const Math::Point3D& hitPoint, const Math::Point3D& lightPos, IPrimitive* self, const std::vector<IPrimitive*>& primitives)
    {
        Math::Vector3D toLight = lightPos - hitPoint;
        double distToLight = toLight.length();
        Math::Vector3D dir = toLight.normalize();

        Math::Point3D shadowOrigin(
            hitPoint.x + dir.x * 1e-4,
            hitPoint.y + dir.y * 1e-4,
            hitPoint.z + dir.z * 1e-4
        );

        Ray shadowRay(shadowOrigin, dir);

        for (auto* primitive : primitives) {
            if (!primitive || primitive == self)
                continue;
            if (!primitive->hits(shadowRay))
                continue;
            double t = shadowRay.t;
            if (t > 1e-4 && t < distToLight)
                return true;
        }
        return false;
    }

    // BVH-accelerated version
    bool isInShadow(const Math::Point3D& hitPoint, const Math::Point3D& lightPos, IPrimitive* self, const RayTracer::BVH& bvh)
    {
        Math::Vector3D toLight = lightPos - hitPoint;
        double distToLight = toLight.length();
        Math::Vector3D dir = toLight.normalize();

        Math::Point3D shadowOrigin(
            hitPoint.x + dir.x * 1e-4,
            hitPoint.y + dir.y * 1e-4,
            hitPoint.z + dir.z * 1e-4
        );

        Ray shadowRay(shadowOrigin, dir);

        // Use BVH for intersection test (early exit)
        return bvh.rayHitsAny(shadowRay, self, distToLight);
    }

}
