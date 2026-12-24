/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Ray
*/

#ifndef RAY_HPP_
#define RAY_HPP_

#pragma once

#include "../Math/Point3D.hpp"
#include "../Math/Vector3D.hpp"

namespace RayTracer {

    class Ray {
    public:
        Math::Point3D origin;
        Math::Vector3D direction;
        double t;
        Math::Vector3D hitNormal;

        Ray();
        Ray(const Math::Point3D &origin, const Math::Vector3D &direction);

        Math::Point3D at(double t) const;
        void normalize();
    };

}

#endif
