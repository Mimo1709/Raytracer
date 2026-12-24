/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Vector3D
*/

#pragma once
#include <cmath>

namespace Math {

    class Vector3D {
    public:
        double x;
        double y;
        double z;

        Vector3D(double x = 0, double y = 0, double z = 0);

        double length() const;
        double dot(const Vector3D& v) const;
        Vector3D cross(const Vector3D& v) const;
        Vector3D normalize() const;
        Vector3D translate(const Vector3D& v) const;
        Vector3D rotateX(double deg) const;
        Vector3D rotateY(double deg) const;
        Vector3D rotateZ(double deg) const;

        Vector3D operator+(const Vector3D& v) const;
        Vector3D operator-(const Vector3D& v) const;
        Vector3D operator*(double scalar) const;
        Vector3D operator*(const Vector3D& v) const;
        Vector3D operator/(double scalar) const;
        Vector3D& operator+=(const Vector3D& v);
        Vector3D& operator-=(const Vector3D& v);
        bool operator==(const Vector3D& v) const;
    };
}
