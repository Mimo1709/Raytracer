/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Triangle
*/

#pragma once
#include "../../include/RayTracer/APrimitive.hpp"
#include "../../include/RayTracer/Ray.hpp"

namespace RayTracer {
    class Triangle : public APrimitive {
        public:
            Triangle();
            Triangle(const Math::Point3D& a, const Math::Point3D& b, const Math::Point3D& c, const Math::Vector3D& color = Math::Vector3D(1.0, 1.0, 1.0));
            ~Triangle();

            bool hits(Ray &r) override;
            Math::Vector3D getNormal(Math::Point3D pt3d) override;
            std::pair<double, double> getUV(Math::Point3D point) const override;
            RayTracer::AABB getBounds() const override;

        private:
            Math::Point3D pointA;
            Math::Point3D pointB;
            Math::Point3D pointC;
            Math::Vector3D normal;
    };
}
