/*
** EPITECH PROJECT, 2026
** raytracing [WSL: Ubuntu]
** File description:
** Core
*/

#ifndef CORE_HPP_
#define CORE_HPP_

#include <string>
#include "Renderer.hpp"

class Core {
    public:
        Core();
        ~Core();

        void setHeadlessMode(bool headless);
        void loadMap(std::string scene_file);
        void run();
    private:
        std::string _sceneFile;
        bool _headlessMode = false;
        Renderer _renderer;
};

#endif /* !CORE_HPP_ */
