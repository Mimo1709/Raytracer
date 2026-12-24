/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-arcade-7 [WSL : Ubuntu]
** File description:
** DLLoader
*/

#ifndef DLLOADER_HPP_
#define DLLOADER_HPP_

#include <dlfcn.h>
#include <string>
#include <stdexcept>

namespace libdl {
    using ::dlopen;
    using ::dlsym;
    using ::dlerror;
    using ::dlclose;
}

class Exception : public std::exception {
    public:
        explicit Exception(const std::string &msg) : _msg(msg) {}
        const char *what() const noexcept override { return _msg.c_str(); }

    protected:
        std::string _msg;
};

class LoaderError : public Exception {
    public:
        explicit LoaderError(const std::string &msg)
            : Exception("[LoaderError] " + msg) {}
};

template <typename T>
class DLLoader {
    public:
        DLLoader(const std::string &path) : _path(path)
        {
            _handle = libdl::dlopen(path.c_str(), RTLD_LAZY);
            if (!_handle)
                throw LoaderError(libdl::dlerror());
        }
        ~DLLoader() = default;

        T *getInstance()
        {
            using Module = T* (*)(const std::string &);
            Module module = (Module)libdl::dlsym(_handle, "MyEntryPoint");
            if (!module)
                throw LoaderError(libdl::dlerror());
            return module(_path);
        };

        // int getInterfaceType() const
        // {
        //     using InterfaceType = int (*)();
        //     InterfaceType getType = (InterfaceType)libdl::dlsym(_handle, "getInterfaceType");
        //     if (!getType)
        //         throw LoaderError(libdl::dlerror());
        //     return getType();
        // }
        // à changer pour detecter les formes / lumieres

        void *getHandle() const { return _handle; };

    private:
        std::string _path;
        void *_handle;
};

#endif /* !DLLOADER_HPP_ */

