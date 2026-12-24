/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** TextureFactory
*/

#ifndef TEXTUREFACTORY_HPP_
#define TEXTUREFACTORY_HPP_

#include <string>
#include <vector>
#include "ITexture.hpp"

class TextureFactory {
public:
    TextureFactory() = default;
    ~TextureFactory() = default;

    RayTracer::ITexture* CreateChessboard(const Math::Vector3D& colorA, const Math::Vector3D& colorB, double tileSize = 1.0);
    RayTracer::ITexture* CreateReflection(double reflectivity = 0.8);
    RayTracer::ITexture* CreateReflection(const Math::Vector3D& baseColor, double reflectivity = 0.8);
    RayTracer::ITexture* CreateImage(const std::string& path);

    RayTracer::ITexture* loadFromPlugin(const std::string& soPath);

private:
    std::vector<void*> _handles;
};

#endif /* !TEXTUREFACTORY_HPP_ */
