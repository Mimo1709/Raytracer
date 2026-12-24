/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Camera
*/

#include "../../include/RayTracer/Camera.hpp"

using namespace RayTracer;

Camera::Camera()
    : origin(), screen(), fieldOfView(), width(), height()
{
}

Camera::Camera(const Math::Point3D& origin, const Math::Rectangle3D& screen, double fov, int width, int height)
    : origin(origin), screen(screen), fieldOfView(fov), width(width), height(height)
{
}

Ray Camera::ray(double u, double v) const
{
    Math::Point3D target = screen.pointAt(u, v);
    Math::Vector3D direction = target - origin;

    return Ray(origin, direction.normalize());
}

void Camera::setFOV(double deg)
{
    fieldOfView = deg;

    double halfW = std::tan((deg * M_PI / 180.0) / 2.0);
    double halfH = halfW * ((double)height / (double)width);

    screen = Math::Rectangle3D(screen.origin, Math::Vector3D(2.0 * halfW, 0, 0), Math::Vector3D(0, 2.0 * halfH, 0));
}
