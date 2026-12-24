/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** entrypoint
*/

#include "DirectionalLight.hpp"
#include <string>

extern "C" RayTracer::ILight *MyEntryPoint(const std::string &)
{
    return new RayTracer::DirectionalLight();
}

extern "C" RayTracer::ILight *createDirectionalLight(double intensity, double Va, double Vb, double Vc,
    double Da, double Db, double Dc)
{
    return new RayTracer::DirectionalLight(intensity, Math::Vector3D(Va, Vb, Vc), Math::Vector3D(Da, Db, Dc));
}
