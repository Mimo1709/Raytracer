/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** entrypoint
*/

#include "AmbientLight.hpp"
#include <string>

extern "C" RayTracer::ILight *MyEntryPoint(const std::string &)
{
    return new RayTracer::AmbientLight();
}

extern "C" RayTracer::ILight *createAmbientLight(double intensity, double Va, double Vb, double Vc)
{
    return new RayTracer::AmbientLight(intensity, Math::Vector3D(Va, Vb, Vc));
}
