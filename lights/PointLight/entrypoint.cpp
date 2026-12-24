/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** entrypoint
*/

#include "PointLight.hpp"
#include <string>

extern "C" RayTracer::ILight *MyEntryPoint(const std::string &)
{
    return new RayTracer::PointLight();
}

extern "C" RayTracer::ILight *createPointLight(double intensity, double Va, double Vb, double Vc,
    double Pa, double Pb, double Pc)
{
    return new RayTracer::PointLight(intensity, Math::Vector3D(Va, Vb, Vc), Math::Point3D(Pa, Pb, Pc));
}
