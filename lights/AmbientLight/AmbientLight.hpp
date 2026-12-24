/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** AmbientLight
*/

#ifndef AMBIENTLIGHT_HPP_
#define AMBIENTLIGHT_HPP_

#include "../../include/RayTracer/ALight.hpp"

namespace RayTracer {
    class AmbientLight : public ALight {
        public:
            AmbientLight();
            AmbientLight(double newIntensity, Math::Vector3D newColor);
            ~AmbientLight();

            virtual Math::Vector3D getDir() override {return (Math::Vector3D{0, 0, 0});};
            virtual double getIntensity() override {return intensity;};

            double intensity;
    };
};

#endif /* !AMBIENTLIGHT_HPP_ */
