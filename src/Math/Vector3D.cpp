/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Vector3D
*/

#include "../../include/Math/Vector3D.hpp"

using namespace Math;

Vector3D::Vector3D(double x, double y, double z)
    : x(x), y(y), z(z)
{
}

Vector3D Vector3D::operator+(const Vector3D& v) const
{
    return Vector3D(this->x + v.x, this->y + v.y, this->z + v.z);
}

Vector3D Vector3D::operator-(const Vector3D& v) const
{
    return Vector3D(this->x - v.x, this->y - v.y, this->z - v.z);
}

Vector3D Vector3D::operator*(double scalar) const
{
    return Vector3D(this->x * scalar, this->y * scalar, this->z * scalar);
}

Vector3D Vector3D::operator*(const Vector3D& v) const
{
    return Vector3D(this->x * v.x, this->y * v.y, this->z * v.z);
}

Vector3D Vector3D::operator/(double scalar) const
{
    return Vector3D(this->x / scalar, this->y / scalar, this->z / scalar);
}

Vector3D& Vector3D::operator+=(const Vector3D& v)
{
    this->x += v.x;
    this->y += v.y;
    this->z += v.z;
    return *this;
}

Vector3D& Vector3D::operator-=(const Vector3D& v)
{
    this->x -= v.x;
    this->y -= v.y;
    this->z -= v.z;
    return *this;
}

bool Vector3D::operator==(const Vector3D& v) const
{
    return (v.x == this->x && v.y == this->y && v.z == this->z);
}

double Vector3D::length() const
{
    return sqrt(this->x * this->x + this->y * this->y + this->z * this->z);
}

double Vector3D::dot(const Vector3D& v) const
{
    return this->x * v.x + this->y * v.y + this->z * v.z;
}

Vector3D Vector3D::cross(const Vector3D& v) const
{
    Vector3D newVect;

    newVect.x = this->y * v.z - this->z * v.y;
    newVect.y = this->z * v.x - this->x * v.z;
    newVect.z = this->x * v.y - this->y * v.x;
    return newVect;
}

Vector3D Vector3D::normalize() const
{
    double len = this->length();
    if (len == 0)
        return Vector3D(0, 0, 0);
    return Vector3D(this->x / len, this->y / len, this->z / len);
}

Vector3D Vector3D::translate(const Vector3D& v) const
{
    return Vector3D (x + v.x, y + v.y, z + v.z);
}

Vector3D Vector3D::rotateX(double deg) const
{
    double rad = deg * M_PI / 180.0;
    double cosA = cos(rad);
    double sinA = sin(rad);

    double newY = y * cosA - z * sinA;
    double newZ = y * sinA + z * cosA;

    return Vector3D(x, newY, newZ);
}

Vector3D Vector3D::rotateY(double deg) const
{
    double rad = deg * M_PI / 180.0;
    double cosA = cos(rad);
    double sinA = sin(rad);

    double newX = x * cosA + z * sinA;
    double newZ = -x * sinA + z * cosA;

    return Vector3D(newX, y, newZ);
}

Vector3D Vector3D::rotateZ(double deg) const
{
    double rad = deg * M_PI / 180.0;
    double cosA = cos(rad);
    double sinA = sin(rad);

    double newX = x * cosA - y * sinA;
    double newY = x * sinA + y * cosA;

    return Vector3D(newX, newY, z);
}
