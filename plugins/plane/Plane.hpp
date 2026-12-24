/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Plane
*/

#ifndef PLANE_HPP_
#define PLANE_HPP_

#include <cmath>
#include <string>
#include "../../include/RayTracer/APrimitive.hpp"
#include "../../include/RayTracer/Ray.hpp"

namespace RayTracer {

    class Plane : public APrimitive {
        public:
            Plane();
            Plane(char axis, double position, const Math::Vector3D& color = Math::Vector3D(0.0, 0.0, 1.0));
            ~Plane();

            char axis;
            double position;

            bool hits(Ray& r) override;
            Math::Vector3D getNormal(Math::Point3D pt3d) override;
            std::pair<double, double> getUV(Math::Point3D point) const override;
            RayTracer::AABB getBounds() const override;
    };

}

#endif /* !PLANE_HPP_ */