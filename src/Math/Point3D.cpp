/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Point3D
*/

#include "../../include/Math/Point3D.hpp"

using namespace Math;


Point3D::Point3D(double x, double y, double z)
    : x(x), y(y), z(z)
{
}

Point3D Point3D::operator+(const Vector3D& v) const
{
    return Point3D(this->x + v.x, this->y + v.y, this->z + v.z);
}

Point3D Point3D::operator-(const Vector3D& v) const
{
    return Point3D(this->x - v.x, this->y - v.y, this->z - v.z);
}

Point3D& Point3D::operator+=(const Vector3D& v)
{
    this->x += v.x;
    this->y += v.y;
    this->z += v.z;
    return *this;
}

Vector3D Point3D::operator-(const Point3D& p) const
{
    return Vector3D(this->x - p.x, this->y - p.y, this->z - p.z);
}

bool Point3D::operator==(const Point3D& p) const
{
    return (this->x == p.x && this->y == p.y && this->z == p.z);
}
