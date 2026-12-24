/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** PointLight
*/

#ifndef POINTLIGHT_HPP_
#define POINTLIGHT_HPP_

#include "../../include/RayTracer/ALight.hpp"
#include "../../include/Math/Point3D.hpp"
#include "string"

namespace RayTracer {
    class PointLight : public ALight {
        public:
            PointLight();
            PointLight(double newIntensity, Math::Vector3D newColor, Math::Point3D newPosition);
            ~PointLight();

            Math::Vector3D getDir() override;
            double getIntensity() override;
            Math::Point3D getPosition() const;

            double intensity;
            Math::Point3D Position;
    };
}

#endif /* !POINTLIGHT_HPP_ */
