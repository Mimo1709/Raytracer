/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** SFMLDisplay
*/

#ifndef SFMLDISPLAY_HPP_
#define SFMLDISPLAY_HPP_

#pragma once

#include <string>
#include <stdexcept>

#include <SFML/Graphics.hpp>

#include "../Math/Vector3D.hpp"

namespace RayTracer {

    class SFMLDisplay {
    public:
        SFMLDisplay(unsigned int width, unsigned int height, const std::string& title = "Raytracer");
        SFMLDisplay(const SFMLDisplay&) = delete;
        SFMLDisplay& operator=(const SFMLDisplay&) = delete;

        void setPixel(unsigned int x, unsigned int y, const Math::Vector3D& color);
        bool refresh();
        void waitClose();
        void saveToFile(const std::string& path) const;
        unsigned int width() const;
        unsigned int height() const;
        bool isOpen() const;

    private:
        unsigned int _width;
        unsigned int _height;

        sf::RenderWindow _window;
        sf::Image _image;
        sf::Texture _texture;
        sf::Sprite _sprite;
    };

}

#endif /* !SFMLDISPLAY_HPP_ */
