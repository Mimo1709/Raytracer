/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** LightFactory
*/

#ifndef LIGHTFACTORY_HPP_
#define LIGHTFACTORY_HPP_

#pragma once

#include "ILight.hpp"
#include "DLLoader.hpp"
#include <string>
#include <vector>

class LightFactory {
    public:
        LightFactory() = default;
        ~LightFactory() = default;

        RayTracer::ILight* CreateAmbient(double intensity, Math::Vector3D color);
        RayTracer::ILight* CreateDirectional(double intensity, Math::Vector3D color, Math::Vector3D direction);
        RayTracer::ILight* CreatePoint(double intensity, Math::Vector3D color, Math::Point3D position);

    private:
    std::vector<void*> _handles;

    RayTracer::ILight* loadFromPlugin(const std::string& soPath);
};

#endif /* !LIGHTFACTORY_HPP_ */
