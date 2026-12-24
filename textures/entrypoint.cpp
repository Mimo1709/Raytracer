/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** entrypoint
*/

#include "ChessboardTexture.hpp"

extern "C" RayTracer::ITexture *MyEntryPoint(const std::string &)
{
    return new RayTracer::ChessboardTexture();
}

extern "C" RayTracer::ITexture* createChessboard(double ar, double ag, double ab,
    double br, double bg, double bb, double tileSize)
{
    return new RayTracer::ChessboardTexture(Math::Vector3D(ar, ag, ab), Math::Vector3D(br, bg, bb), tileSize);
}
