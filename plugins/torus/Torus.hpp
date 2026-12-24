/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Torus
*/

#ifndef TORUS_HPP_
#define TORUS_HPP_

#include "../../include/RayTracer/APrimitive.hpp"
#include "../../include/RayTracer/Ray.hpp"

namespace RayTracer {

    class Torus : public APrimitive {
        public:
            Torus();
            Torus(const Math::Point3D& center, double majorRadius, double minorRadius, const Math::Vector3D& color = Math::Vector3D(1.0, 0.5, 0.0));
            ~Torus();

            Math::Point3D center;
            double majorRadius;  // Distance from torus center to tube center
            double minorRadius;  // Radius of the tube itself

            bool hits(Ray &r) override;
            Math::Vector3D getNormal(Math::Point3D pt3d) override;
            std::pair<double, double> getUV(Math::Point3D point) const override;
            RayTracer::AABB getBounds() const override;
    };

}

#endif /* !TORUS_HPP_ */
