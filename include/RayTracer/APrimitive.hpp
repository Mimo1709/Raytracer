/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** APrimitive - Abstract base class for primitives
*/

#ifndef APRIMITIVE_HPP_
#define APRIMITIVE_HPP_

#pragma once

#include "IPrimitive.hpp"
#include "../Math/Vector3D.hpp"

namespace RayTracer {

    class APrimitive : public IPrimitive {
    public:
        virtual ~APrimitive() = default;
        Math::Vector3D getColor() const override {
            return _color;
        }
        void setTexture(RayTracer::ITexture* tex) { _texture = tex; }
        RayTracer::ITexture* getTexture() const   { return _texture; }

    protected:
        APrimitive(const Math::Vector3D& color = Math::Vector3D(1.0, 1.0, 1.0))
            : _color(color) {}

        Math::Vector3D _color;
        ITexture* _texture = nullptr;
    };

}

#endif /* !APRIMITIVE_HPP_ */
