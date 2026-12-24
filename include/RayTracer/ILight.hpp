/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** ILight
*/

#ifndef ILIGHT_HPP_
#define ILIGHT_HPP_

#pragma once

#include "../Math/Vector3D.hpp"
#include "../Math/Point3D.hpp"

namespace RayTracer {

    class ILight {
    public:
        virtual ~ILight() = default;

        virtual Math::Vector3D getDir() = 0;
        virtual double getIntensity() = 0;
        virtual Math::Vector3D getColor() const = 0;
    };

}

#endif /* !ILIGHT_HPP_ */
