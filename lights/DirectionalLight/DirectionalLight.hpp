/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** DirectionalLight
*/

#ifndef DIRECTIONALLIGHT_HPP_
#define DIRECTIONALLIGHT_HPP_

#include "../../include/RayTracer/ALight.hpp"

namespace RayTracer {
    class DirectionalLight : public ALight {
        public:
            DirectionalLight();
            DirectionalLight(double newIntensity, Math::Vector3D newColor, Math::Vector3D newDirection);
            ~DirectionalLight();

            virtual Math::Vector3D getDir() override {return Direction;};
            virtual double getIntensity() override {return intensity;};

            double intensity;
            Math::Vector3D Direction;
    };
}

#endif /* !DIRECTIONALLIGHT_HPP_ */
