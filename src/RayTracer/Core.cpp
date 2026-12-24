/*
** EPITECH PROJECT, 2026
** raytracing [WSL: Ubuntu]
** File description:
** Core
*/

#include "../../include/RayTracer/Core.hpp"
#include <stdexcept>
#include <iostream>

Core::Core()
{
}

Core::~Core()
{
}

void Core::setHeadlessMode(bool headless)
{
	_headlessMode = headless;
	if (_headlessMode)
		std::cout << "Headless mode enabled (PNG output only)\n";
}

void Core::loadMap(std::string scene_file)
{
	_sceneFile = scene_file;
}

void Core::run()
{
	if (_sceneFile.empty())
		throw std::runtime_error("No scene file loaded");
	if (_headlessMode)
		_renderer.setForceHeadless(true);
	_renderer.runFromFile(_sceneFile);
}

