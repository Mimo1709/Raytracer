/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Tanglecube - A quartic surface
*/

#pragma once

#include "../../include/RayTracer/APrimitive.hpp"
#include "../../include/RayTracer/Ray.hpp"

namespace RayTracer {
    class Tanglecube : public APrimitive {
        public:
            Tanglecube();
            Tanglecube(const Math::Point3D& center, double scale, const Math::Vector3D& color);
            ~Tanglecube();

            bool hits(Ray &r) override;
            Math::Vector3D getNormal(Math::Point3D pt3d) override;
            std::pair<double, double> getUV(Math::Point3D point) const override;
            RayTracer::AABB getBounds() const override;

        private:
            Math::Point3D center;
            double scale;

            double implicitFunction(const Math::Point3D& p) const;
            Math::Vector3D implicitGradient(const Math::Point3D& p) const;
    };
}
