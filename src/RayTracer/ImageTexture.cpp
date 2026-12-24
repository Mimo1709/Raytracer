#include "../../include/RayTracer/ImageTexture.hpp"
#include <iostream>

ImageTexture::ImageTexture(const std::string& path)
{
    _valid = _image.loadFromFile(path);
    if (!_valid) {
        std::cerr << "[ImageTexture] Failed to load image: " << path << std::endl;
    }
}

Math::Vector3D ImageTexture::getColor(double u, double v, const Math::Vector3D&)
const
{
    if (!_valid)
        return Math::Vector3D(1.0, 1.0, 1.0);

    if (u < 0.0) u = 0.0;
    if (u > 1.0) u = 1.0;
    if (v < 0.0) v = 0.0;
    if (v > 1.0) v = 1.0;

    sf::Vector2u size = _image.getSize();
    if (size.x == 0 || size.y == 0)
        return Math::Vector3D(1.0, 1.0, 1.0);

    unsigned int x = static_cast<unsigned int>(u * (size.x - 1));
    // flip v because many UV conventions have v=0 at bottom
    unsigned int y = static_cast<unsigned int>((1.0 - v) * (size.y - 1));

    sf::Color px = _image.getPixel(x, y);
    return Math::Vector3D(px.r / 255.0, px.g / 255.0, px.b / 255.0);
}
