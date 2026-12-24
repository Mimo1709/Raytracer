/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** FileWatcher
*/

#include "../../include/RayTracer/FileWatcher.hpp"

void FileWatcher::start()
{
    _running = true;
    _lastWrite = std::filesystem::last_write_time(_path);

    _thread = std::thread([this]() {
        while (_running) {
            std::this_thread::sleep_for(
                std::chrono::milliseconds(_intervalMs)
            );
            try {
                auto current = std::filesystem::last_write_time(_path);
                if (current != _lastWrite) {
                    _lastWrite = current;
                    _onChange();
                }
            } catch (...) {
                // Ignore errors (e.g. file deleted)
            }
        }
    });
}

void FileWatcher::stop()
{
    _running = false;
    if (_thread.joinable())
        _thread.join();
}
