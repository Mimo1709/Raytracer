/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Scene
*/

#ifndef SCENE_HPP_
    #define SCENE_HPP_
    #include <string>
    #include <string>
    #include <iostream>
    #include <fstream>
    #include <vector>
    #include "Error.hpp"
    #include <iomanip>
namespace RayTracer {

    class Scene {
        public:
            Scene();
            ~Scene();

            std::vector<char> loadMap(std::string scene_file);
        protected:
        private:
    };

}
#endif /* !SCENE_HPP_ */
