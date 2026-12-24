/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** AmbientOcclusion
*/

#ifndef AMBIENTOCCLUSION_HPP_
#define AMBIENTOCCLUSION_HPP_

#pragma once

#include <vector>
#include "../Math/Vector3D.hpp"
#include "../Math/Point3D.hpp"
#include "IPrimitive.hpp"
#include "Ray.hpp"

namespace RayTracer {
    class BVH;  // Forward declaration

    // Returns a factor in [0, 1]:
    //   1.0 = fully lit (no occlusion)
    //   0.0 = fully occluded
    //
    // numSamples : number of random rays cast (16–64 is a good range)
    // maxDistance: rays beyond this length are ignored (world-unit radius)
    double computeAO(
        const Math::Point3D&               hitPoint,
        const Math::Vector3D&              normal,
        const RayTracer::IPrimitive*       self,
        const std::vector<RayTracer::IPrimitive*>& primitives,
        int    numSamples   = 32,
        double maxDistance  = 5.0
    );

    // BVH-accelerated version
    double computeAO(
        const Math::Point3D&               hitPoint,
        const Math::Vector3D&              normal,
        const RayTracer::IPrimitive*       self,
        const RayTracer::BVH&              bvh,
        int    numSamples   = 32,
        double maxDistance  = 5.0
    );

} // namespace RayTracer

#endif /* !AMBIENTOCCLUSION_HPP_ */
