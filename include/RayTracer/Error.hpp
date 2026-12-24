/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-tekspice-8 [WSL : Ubuntu]
** File description:
** Error
*/

#ifndef ERROR_HPP_
#define ERROR_HPP_

#include <exception>
#include <string>

class Error : public std::exception {
    public:
        explicit Error(const std::string &msg) : _msg(msg) {}
        const char *what() const noexcept override { return _msg.c_str(); }

    protected:
        std::string _msg;
};

class CoreError : public Error {
    public:
        explicit CoreError(const std::string &msg) : Error(msg) {}
};

class FactoryError : public Error {
    public:
        explicit FactoryError(const std::string &msg) : Error(msg) {}
};

class LoaderError : public Error {
    public:
        explicit LoaderError(const std::string &msg) : Error(msg) {}
};

class DisplayError : public Error {
    public:
        explicit DisplayError(const std::string &msg) : Error(msg) {}
};

#endif /* !ERROR_HPP_ */
