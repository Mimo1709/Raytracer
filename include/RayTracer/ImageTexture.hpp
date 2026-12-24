/*
** ImageTexture: load image files and sample colors by UV
*/
#ifndef IMAGETEXTURE_HPP_
#define IMAGETEXTURE_HPP_

#include "ITexture.hpp"
#include <SFML/Graphics.hpp>
#include <string>

class ImageTexture : public RayTracer::ITexture {
public:
    ImageTexture(const std::string& path);
    ~ImageTexture() override = default;

    Math::Vector3D getColor(double u, double v, const Math::Vector3D& point) const override;
    bool isValid() const { return _valid; }

private:
    sf::Image _image;
    bool _valid = false;
};

#endif /* !IMAGETEXTURE_HPP_ */
