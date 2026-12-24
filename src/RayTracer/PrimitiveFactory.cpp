/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** PrimitiveFactory
*/

#include "../../include/RayTracer/PrimitiveFactory.hpp"
#include <dlfcn.h>
#include <stdexcept>
#include <string>

RayTracer::IPrimitive* PrimitiveFactory::loadFromPlugin(const std::string& soPath)
{
    void* handle = dlopen(soPath.c_str(), RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlopen failed: ") + dlerror());
    _handles.push_back(handle);

    using EntryPoint = RayTracer::IPrimitive* (*)(const std::string&);
    EntryPoint create = reinterpret_cast<EntryPoint>(dlsym(handle, "MyEntryPoint"));
    if (!create)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlsym failed: ") + dlerror());

    return create(soPath);
}

RayTracer::IPrimitive* PrimitiveFactory::CreateSphere(const Math::Point3D& center, double radius, const Math::Vector3D& color)
{
    void* handle = dlopen("./plugins/Primitives/libsphere.so", RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlopen sphere: ") + dlerror());
    _handles.push_back(handle);

    using CreateFn = RayTracer::IPrimitive* (*)(double, double, double, double, double, double, double);
    CreateFn fn = reinterpret_cast<CreateFn>(dlsym(handle, "createSphere"));
    if (!fn)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlsym createSphere: ") + dlerror());

    return fn(center.x, center.y, center.z, radius, color.x, color.y, color.z);
}

RayTracer::IPrimitive* PrimitiveFactory::CreatePlane(char axis, double position, const Math::Vector3D& color)
{
    void* handle = dlopen("./plugins/Primitives/libplane.so", RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlopen plane: ") + dlerror());
    _handles.push_back(handle);

    using CreateFn = RayTracer::IPrimitive* (*)(char, double, double, double, double);
    CreateFn fn = reinterpret_cast<CreateFn>(dlsym(handle, "createPlane"));
    if (!fn)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlsym createPlane: ") + dlerror());

    return fn(axis, position, color.x, color.y, color.z);
}

RayTracer::IPrimitive* PrimitiveFactory::CreateCone(const Math::Point3D& apex, double angle, double height, const Math::Vector3D& color, double rx, double ry, double rz)
{
    void* handle = dlopen("./plugins/Primitives/libcone.so", RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlopen cone: ") + dlerror());
    _handles.push_back(handle);

    using CreateFn = RayTracer::IPrimitive* (*)(double, double, double, double, double, double, double, double, double, double, double);
    CreateFn fn = reinterpret_cast<CreateFn>(dlsym(handle, "createCone"));
    if (!fn)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlsym createCone: ") + dlerror());

    return fn(apex.x, apex.y, apex.z, angle, height, rx, ry, rz, color.x, color.y, color.z);
}

RayTracer::IPrimitive* PrimitiveFactory::CreateCylinder(const Math::Point3D& center, double radius, double height, const Math::Vector3D& color, double rx, double ry, double rz)
{
    void* handle = dlopen("./plugins/Primitives/libcylinder.so", RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlopen cylinder: ") + dlerror());
    _handles.push_back(handle);

    using CreateFn = RayTracer::IPrimitive* (*)(double, double, double, double, double, double, double, double, double, double, double);
    CreateFn fn = reinterpret_cast<CreateFn>(dlsym(handle, "createCylinder"));
    if (!fn)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlsym createCylinder: ") + dlerror());

    return fn(center.x, center.y, center.z, radius, height, rx, ry, rz, color.x, color.y, color.z);
}

RayTracer::IPrimitive* PrimitiveFactory::CreateTriangle(const Math::Point3D& a, const Math::Point3D& b, const Math::Point3D& c, const Math::Vector3D& color)
{
    void* handle = dlopen("./plugins/Primitives/libtriangle.so", RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlopen triangle: ") + dlerror());
    _handles.push_back(handle);

    using CreateFn = RayTracer::IPrimitive* (*)(double, double, double, double, double, double, double, double, double, double, double, double);
    CreateFn fn = reinterpret_cast<CreateFn>(dlsym(handle, "createTriangle"));
    if (!fn)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlsym createTriangle: ") + dlerror());

    return fn(a.x, a.y, a.z, b.x, b.y, b.z, c.x, c.y, c.z, color.x, color.y, color.z);
}

RayTracer::IPrimitive* PrimitiveFactory::CreateTorus(const Math::Point3D& center, double majorRadius, double minorRadius, const Math::Vector3D& color)
{
    void* handle = dlopen("./plugins/Primitives/libtorus.so", RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlopen torus: ") + dlerror());
    _handles.push_back(handle);

    using CreateFn = RayTracer::IPrimitive* (*)(double, double, double, double, double, double, double, double);
    CreateFn fn = reinterpret_cast<CreateFn>(dlsym(handle, "createTorus"));
    if (!fn)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlsym createTorus: ") + dlerror());

    return fn(center.x, center.y, center.z, majorRadius, minorRadius, color.x, color.y, color.z);
}

RayTracer::IPrimitive* PrimitiveFactory::CreateMandelbulb(const Math::Point3D& center, double scale, const Math::Vector3D& color, int power, int maxIter)
{
    void* handle = dlopen("./plugins/Primitives/libmandelbulb.so", RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlopen mandelbulb: ") + dlerror());
    _handles.push_back(handle);

    using CreateFn = RayTracer::IPrimitive* (*)(double, double, double, double, int, int, double, double, double);
    CreateFn fn = reinterpret_cast<CreateFn>(dlsym(handle, "createMandelbulb"));
    if (!fn)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlsym createMandelbulb: ") + dlerror());

    return fn(center.x, center.y, center.z, scale, power, maxIter, color.x, color.y, color.z);
}
