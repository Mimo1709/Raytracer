/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Camera
*/

#ifndef CAMERA_HPP_
#define CAMERA_HPP_

#pragma once

#include "../Math/Point3D.hpp"
#include "../Math/Vector3D.hpp"
#include "../Math/Rectangle3D.hpp"
#include "Ray.hpp"

namespace RayTracer {

    class Camera {
    public:
        Math::Point3D origin;
        Math::Rectangle3D screen;
        double fieldOfView;
        int width;
        int height;

        Camera();
        Camera(const Math::Point3D& origin, const Math::Rectangle3D& screen, double fov, int width, int height);

        Ray ray(double u, double v) const;
        void setFOV(double deg);
    };

}

#endif /* !CAMERA_HPP_ */
