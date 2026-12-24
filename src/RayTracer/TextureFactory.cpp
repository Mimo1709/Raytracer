/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** TextureFactory
*/

#include "TextureFactory.hpp"
#include "../../textures/ChessboardTexture.hpp"
#include "../../textures/ReflectionTexture.hpp"
#include "../../include/RayTracer/ImageTexture.hpp"
#include <dlfcn.h>
#include <stdexcept>

RayTracer::ITexture* TextureFactory::loadFromPlugin(const std::string& soPath)
{
    void* handle = dlopen(soPath.c_str(), RTLD_LAZY);
    if (!handle)
        throw std::runtime_error(std::string("[TextureFactory] dlopen failed: ") + dlerror());
    _handles.push_back(handle);

    using EntryPoint = RayTracer::ITexture* (*)(const std::string&);
    EntryPoint create = reinterpret_cast<EntryPoint>(dlsym(handle, "MyEntryPoint"));
    if (!create)
        throw std::runtime_error(std::string("[TextureFactory] dlsym failed: ") + dlerror());

    return create(soPath);
}

RayTracer::ITexture* TextureFactory::CreateChessboard(const Math::Vector3D& colorA, const Math::Vector3D& colorB, double tileSize)
{
    return new RayTracer::ChessboardTexture(colorA, colorB, tileSize);
}

RayTracer::ITexture* TextureFactory::CreateReflection(double reflectivity)
{
    return new RayTracer::ReflectionTexture(reflectivity);
}

RayTracer::ITexture* TextureFactory::CreateReflection(const Math::Vector3D& baseColor, double reflectivity)
{
    return new RayTracer::ReflectionTexture(baseColor, reflectivity);
}

RayTracer::ITexture* TextureFactory::CreateImage(const std::string& path)
{
    return new ImageTexture(path);
}
