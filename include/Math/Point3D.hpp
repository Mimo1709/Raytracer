/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Point3D
*/

#pragma once

#include "Vector3D.hpp"

namespace Math {

    class Point3D {
    public:
        double x;
        double y;
        double z;

        Point3D(double x = 0, double y = 0, double z = 0);

        Point3D operator+(const Vector3D& v) const;
        Point3D operator-(const Vector3D& v) const;
        Point3D& operator+=(const Vector3D& v);
        Vector3D operator-(const Point3D& p) const;
        bool operator==(const Point3D& p) const;
    };

}