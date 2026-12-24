/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** FileWatcher
*/

#ifndef FILEWATCHER_HPP_
#define FILEWATCHER_HPP_

#pragma once
#include <string>
#include <filesystem>
#include <functional>
#include <thread>
#include <atomic>
#include <chrono>

class FileWatcher {
public:
    using Callback = std::function<void()>;

    FileWatcher(const std::string& path, Callback onChange, int intervalMs = 500)
        : _path(path) , _onChange(onChange) , _intervalMs(intervalMs) , _running(false)
    {}

    ~FileWatcher() { stop(); }

    void start();
    void stop();

private:
    std::string _path;
    Callback _onChange;
    int _intervalMs;
    std::atomic<bool> _running;
    std::thread _thread;
    std::filesystem::file_time_type _lastWrite;
};

#endif /* !FILEWATCHER_HPP_ */
