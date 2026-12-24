/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** entrypoint
*/

#include "Mandelbulb.hpp"
#include <string>

extern "C" RayTracer::IPrimitive *MyEntryPoint(const std::string &)
{
    return new RayTracer::Mandelbulb({0.0, 0.0, 0.0}, 60.0, {1.0, 1.0, 1.0}, 8, 64);
}

extern "C" RayTracer::IPrimitive *createMandelbulb(double cx, double cy, double cz, double scale, int power, int maxIter, double r, double g, double b)
{
    return new RayTracer::Mandelbulb({cx, cy, cz}, scale, {r, g, b}, power, maxIter);
}
