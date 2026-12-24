/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** ALight - Abstract base class for lights
*/

#ifndef ALIGHT_HPP_
#define ALIGHT_HPP_

#pragma once

#include "ILight.hpp"
#include "../Math/Vector3D.hpp"

namespace RayTracer {

    class ALight : public ILight {
    public:
        virtual ~ALight() = default;
        Math::Vector3D getColor() const override {
            return _color;
        }

    protected:
        ALight(const Math::Vector3D& color = Math::Vector3D(1.0, 1.0, 1.0))
            : _color(color) {}

        Math::Vector3D _color;
    };

}

#endif /* !ALIGHT_HPP_ */
