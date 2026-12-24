/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** ITexture
*/

#ifndef ITEXTURE_HPP_
#define ITEXTURE_HPP_
#pragma once

#include "../Math/Vector3D.hpp"

namespace RayTracer {

class ITexture {
public:
    virtual ~ITexture() = default;

    virtual Math::Vector3D getColor(double u, double v, const Math::Vector3D& point) const = 0;
};

}

#endif /* !ITEXTURE_HPP_ */
