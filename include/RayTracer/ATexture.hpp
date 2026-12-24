/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** ATexture - Abstract base class for textures
*/

#ifndef ATEXTURE_HPP_
#define ATEXTURE_HPP_

#pragma once

#include "ITexture.hpp"
#include "../Math/Vector3D.hpp"

namespace RayTracer {

    class ATexture : public ITexture {
    public:
        virtual ~ATexture() = default;

        Math::Vector3D getColor(double u, double v, const Math::Vector3D& point) const override = 0;

    protected:
        ATexture(const Math::Vector3D& colorA = Math::Vector3D(1.0, 1.0, 1.0), const Math::Vector3D& colorB = Math::Vector3D(0.0, 0.0, 0.0))
            : _colorA(colorA), _colorB(colorB) {}

        Math::Vector3D _colorA;
        Math::Vector3D _colorB;
    };

}

#endif /* !ATEXTURE_HPP_ */
