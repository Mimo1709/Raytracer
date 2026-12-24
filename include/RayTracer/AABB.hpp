/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** AABB - Axis-Aligned Bounding Box
*/

#ifndef AABB_HPP_
#define AABB_HPP_

#pragma once

#include "../Math/Point3D.hpp"
#include "../Math/Vector3D.hpp"

namespace RayTracer {

    class Ray;

    // Axis-Aligned Bounding Box
    class AABB {
    public:
        Math::Point3D min;
        Math::Point3D max;

        AABB();
        AABB(const Math::Point3D& min, const Math::Point3D& max);

        // Expand the bounding box to include another AABB
        void expand(const AABB& other);
        
        // Expand the bounding box to include a point
        void expand(const Math::Point3D& point);

        // Get the center point of the AABB
        Math::Point3D center() const;

        // Get the surface area (for SAH - Surface Area Heuristic)
        double surfaceArea() const;

        // Check if a ray intersects with this AABB
        bool rayIntersects(const Ray& ray) const;

        // Get the longest axis (0=x, 1=y, 2=z)
        int longestAxis() const;
    };

}

#endif // AABB_HPP_
