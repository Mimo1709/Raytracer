/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** ChessboardTexture
*/

#ifndef CHESSBOARDTEXTURE_HPP_
#define CHESSBOARDTEXTURE_HPP_

#include "../include/RayTracer/ATexture.hpp"
#include <string>

namespace RayTracer {

class ChessboardTexture : public ATexture {
public:
    ChessboardTexture(const Math::Vector3D& colorA,
    const Math::Vector3D& colorB, double tileSize = 1.0);
    ~ChessboardTexture() override = default;

    Math::Vector3D getColor(double u, double v, const Math::Vector3D& point) const override;

private:
    double _tileSize;
};

}

#endif /* !CHESSBOARDTEXTURE_HPP_ */
