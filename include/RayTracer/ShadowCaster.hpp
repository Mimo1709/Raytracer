/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** ShadowCaster
*/

#ifndef SHADOWCASTER_HPP_
#define SHADOWCASTER_HPP_

#include <vector>
#include "../Math/Point3D.hpp"
#include "IPrimitive.hpp"
#include "Ray.hpp"

namespace RayTracer {
    class BVH;  // Forward declaration

    bool isInShadow(
        const Math::Point3D& hitPoint,
        const Math::Point3D& lightPos,
        IPrimitive* self,
        const std::vector<IPrimitive*>& primitives
    );

    // BVH-accelerated version
    bool isInShadow(
        const Math::Point3D& hitPoint,
        const Math::Point3D& lightPos,
        IPrimitive* self,
        const RayTracer::BVH& bvh
    );

}

#endif /* !SHADOWCASTER_HPP_ */
