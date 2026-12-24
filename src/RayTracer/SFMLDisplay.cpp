/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** SFMLDisplay
*/

#include "../../include/RayTracer/SFMLDisplay.hpp"

using namespace RayTracer;

SFMLDisplay::SFMLDisplay(unsigned int width, unsigned int height, const std::string& title)
    : _width(width), _height(height)
{
    _window.create(sf::VideoMode(width, height), title, sf::Style::Close | sf::Style::Titlebar);

    _window.setFramerateLimit(60);
    _image.create(width, height, sf::Color::Black);

    if (!_texture.create(width, height))
        throw std::runtime_error("SFMLDisplay: cannot create texture");

    _sprite.setTexture(_texture);
}

void SFMLDisplay::setPixel(unsigned int x, unsigned int y, const Math::Vector3D& color)
{
    auto clamp = [](double v) -> sf::Uint8 {
        if (v < 0.0)
            v = 0.0;
        if (v > 1.0)
            v = 1.0;

        return static_cast<sf::Uint8>(v * 255.99);
    };

    _image.setPixel(x, y, sf::Color(
        clamp(color.x),
        clamp(color.y),
        clamp(color.z)
    ));
}

bool SFMLDisplay::refresh()
{
    sf::Event event;

    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            _window.close();
            return false;
        }

        if (event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::Escape) {
            _window.close();
            return false;
        }
    }

    _texture.update(_image);

    _window.clear();
    _window.draw(_sprite);
    _window.display();

    return _window.isOpen();
}

void SFMLDisplay::waitClose()
{
    while (_window.isOpen()) {
        sf::Event event;

        while (_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                _window.close();

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                _window.close();
        }

        _texture.update(_image);

        _window.clear();
        _window.draw(_sprite);
        _window.display();
    }
}

void SFMLDisplay::saveToFile(const std::string& path) const
{
    if (!_image.saveToFile(path))
        throw std::runtime_error("SFMLDisplay: cannot save to " + path);
}

unsigned int SFMLDisplay::width() const
{
    return _width;
}

unsigned int SFMLDisplay::height() const
{
    return _height;
}

bool SFMLDisplay::isOpen() const
{
    return _window.isOpen();
}
