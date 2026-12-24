/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Sphere
*/

#ifndef SPHERE_HPP_
#define SPHERE_HPP_

#include "../../include/RayTracer/APrimitive.hpp"
#include "../../include/RayTracer/Ray.hpp"

namespace RayTracer {

    class Sphere : public APrimitive{
        public:
            Sphere();
            Sphere(const Math::Point3D& center, double radius, const Math::Vector3D& color = Math::Vector3D(1.0, 0.0, 0.0));
            ~Sphere();

            double radius;
            Math::Point3D center;
            bool hits(Ray &r) override;
            Math::Vector3D getNormal(Math::Point3D pt3d) override;
            std::pair<double, double> getUV(Math::Point3D point) const override;
            RayTracer::AABB getBounds() const override;
    };

}

#endif /* !SPHERE_HPP_ */
