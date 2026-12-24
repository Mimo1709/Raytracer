/*
** EPITECH PROJECT, 2026
** raytracing [WSL: Ubuntu]
** File description:
** Cone
*/

#pragma once

#include "../../include/RayTracer/APrimitive.hpp"
#include "../../include/RayTracer/Ray.hpp"

namespace RayTracer {
    class Cone : public APrimitive {
        public:
            Cone();
            Cone(const Math::Point3D& apex, double angle, double height, const Math::Vector3D& color = Math::Vector3D(1.0, 1.0, 0.0), double rx = 0, double ry = 0, double rz = 0);
            ~Cone();

            bool hits(Ray &r) override;
            Math::Vector3D getNormal(Math::Point3D pt3d) override;
            std::pair<double, double> getUV(Math::Point3D point) const override;
            RayTracer::AABB getBounds() const override;

        private:
            double angle;
            double height;
            Math::Point3D apex;
            double rx, ry, rz;
    };
}