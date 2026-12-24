/*
** EPITECH PROJECT, 2026
** $
** File description:
** LightFactory
*/

#include "../../include/RayTracer/LightFactory.hpp"
#include <dlfcn.h>
#include <stdexcept>
#include <string>

RayTracer::ILight* LightFactory::loadFromPlugin(const std::string& soPath)
{
    void* handle = dlopen(soPath.c_str(), RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[PrimitiveFactory] dlopen failed: ") + dlerror());
    _handles.push_back(handle);

    using EntryPoint = RayTracer::ILight* (*)(const std::string&);
    EntryPoint create = reinterpret_cast<EntryPoint>(dlsym(handle, "MyEntryPoint"));
    if (!create)
        throw std::runtime_error(std::string("[LightFacotory] dlsym failed: ") + dlerror());

    return create(soPath);
}

RayTracer::ILight* LightFactory::CreateAmbient(double intensity, Math::Vector3D color)
{
    void* handle = dlopen("./plugins/Lights/libambient.so", RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[LightFactory] dlopen ambient: ") + dlerror());
    _handles.push_back(handle);

    using CreateFn = RayTracer::ILight* (*)(double, double, double, double);
    CreateFn fn = reinterpret_cast<CreateFn>(dlsym(handle, "createAmbientLight"));
    if (!fn)
        throw std::runtime_error(std::string("[LightFactory] dlsym createAmbientLight: ") + dlerror());

    return fn(intensity, color.x, color.y, color.z);
}

RayTracer::ILight* LightFactory::CreateDirectional(double intensity, Math::Vector3D color, Math::Vector3D direction)
{
    void* handle = dlopen("./plugins/Lights/libdirectional.so", RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[LightFactory] dlopen directional: ") + dlerror());
    _handles.push_back(handle);

    using CreateFn = RayTracer::ILight* (*)(double, double, double, double, double, double, double);
    CreateFn fn = reinterpret_cast<CreateFn>(dlsym(handle, "createDirectionalLight"));
    if (!fn)
        throw std::runtime_error(std::string("[LightFactory] dlsym createDirectionalLight: ") + dlerror());

    return fn(intensity, color.x, color.y, color.z, direction.x, direction.y, direction.z);
}

RayTracer::ILight* LightFactory::CreatePoint(double intensity, Math::Vector3D color, Math::Point3D position)
{
    void* handle = dlopen("./plugins/Lights/libpoint.so", RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[LightFactory] dlopen point: ") + dlerror());
    _handles.push_back(handle);

    using CreateFn = RayTracer::ILight* (*)(double, double, double, double, double, double, double);
    CreateFn fn = reinterpret_cast<CreateFn>(dlsym(handle, "createPointLight"));
    if (!fn)
        throw std::runtime_error(std::string("[LightFactory] dlsym createPointLight: ") + dlerror());

    return fn(intensity, color.x, color.y, color.z, position.x, position.y, position.z);
}
