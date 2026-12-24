/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** IPrimitive
*/

#ifndef IPRIMITIVE_HPP_
#define IPRIMITIVE_HPP_

#pragma once

#include "../Math/Vector3D.hpp"
#include "../Math/Point3D.hpp"
#include "ITexture.hpp"
#include "AABB.hpp"
#include "Ray.hpp"

namespace RayTracer {

    class IPrimitive {
    public:
        virtual ~IPrimitive() = default;

        virtual bool hits(Ray& r) = 0;
        virtual Math::Vector3D getColor() const = 0;
        virtual Math::Vector3D getNormal(Math::Point3D pt3d) = 0;
        virtual void setTexture(RayTracer::ITexture* tex) = 0;
        virtual RayTracer::ITexture* getTexture() const = 0;
        virtual std::pair<double, double> getUV(Math::Point3D point) const = 0;
        
        // Get bounding box for BVH acceleration
        virtual RayTracer::AABB getBounds() const = 0;
    };

}

#endif /* !IPRIMITIVE_HPP_ */
