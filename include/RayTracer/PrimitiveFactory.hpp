/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** PrimitiveFactory
*/

#ifndef PRIMITIVEFACTORY_HPP_
#define PRIMITIVEFACTORY_HPP_

#include <string>
#include <vector>
#include "IPrimitive.hpp"
#include "DLLoader.hpp"

class PrimitiveFactory {
public:
    PrimitiveFactory() = default;
    ~PrimitiveFactory() = default;

    RayTracer::IPrimitive* CreateSphere(const Math::Point3D& center, double radius, const Math::Vector3D& color);
    RayTracer::IPrimitive* CreatePlane(char axis, double position, const Math::Vector3D& color);
    RayTracer::IPrimitive* CreateCone(const Math::Point3D& apex, double angle, double height, const Math::Vector3D& color, double rx = 0, double ry = 0, double rz = 0);
    RayTracer::IPrimitive* CreateCylinder(const Math::Point3D& center, double radius, double height, const Math::Vector3D& color, double rx = 0, double ry = 0, double rz = 0);
    RayTracer::IPrimitive* CreateTriangle(const Math::Point3D& a, const Math::Point3D& b, const Math::Point3D& c, const Math::Vector3D& color);
    RayTracer::IPrimitive* CreateTorus(const Math::Point3D& center, double majorRadius, double minorRadius, const Math::Vector3D& color);
    RayTracer::IPrimitive* CreateMandelbulb(const Math::Point3D& center, double scale, const Math::Vector3D& color, int power = 8, int maxIter = 64);
    RayTracer::IPrimitive* loadFromPlugin(const std::string& soPath);

private:
    std::vector<void*> _handles;
};

#endif /* !PRIMITIVEFACTORY_HPP_ */