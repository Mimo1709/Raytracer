/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Rectangle3D
*/

#include "../../include/Math/Rectangle3D.hpp"

using namespace Math;

Rectangle3D::Rectangle3D()
    : origin(), bottom_side(), left_side()
{
}

Rectangle3D::Rectangle3D(const Point3D& origin, const Vector3D& bottom_side, const Vector3D& left_side)
    : origin(origin), bottom_side(bottom_side), left_side(left_side)
{
}

Point3D Rectangle3D::pointAt(double u, double v) const
{
    return origin + bottom_side * u + left_side * v;
}
