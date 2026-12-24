/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** ChessboardTexture
*/

#include "ChessboardTexture.hpp"
#include <cmath>

using namespace RayTracer;

ChessboardTexture::ChessboardTexture(const Math::Vector3D& colorA, const Math::Vector3D& colorB, double tileSize)
    : ATexture(colorA, colorB), _tileSize(tileSize)
{
}

Math::Vector3D ChessboardTexture::getColor(double u, double v,const Math::Vector3D&) const
{

    int iu = static_cast<int>(std::floor(u / _tileSize));
    int iv = static_cast<int>(std::floor(v / _tileSize));

    bool isEven = ((iu + iv) % 2 == 0);
    return isEven ? _colorA : _colorB;
}
