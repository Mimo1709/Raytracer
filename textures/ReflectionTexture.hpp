/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** ReflectionTexture
*/

#ifndef REFLECTIONTEXTURE_HPP_
#define REFLECTIONTEXTURE_HPP_

#include "../include/RayTracer/ATexture.hpp"
#include <cmath>

namespace RayTracer {

class ReflectionTexture : public ATexture {
public:
    ReflectionTexture(double reflectivity = 0.8);
    ReflectionTexture(const Math::Vector3D& baseColor, double reflectivity = 0.8);
    ~ReflectionTexture() override = default;

    Math::Vector3D getColor(double u, double v, const Math::Vector3D& point) const override;

private:
    double _reflectivity;
};

}

#endif /* !REFLECTIONTEXTURE_HPP_ */
