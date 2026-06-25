#pragma once

#include "Exception.hpp"
#include <string>
#include <dlfcn.h>

template<typename T>
class Loader
{
private:
    void *_handle;
    T *_lib;
public:
    Loader(){}
    Loader(std::pair<std::string, std::string> Lib) { loadLib(Lib.first); }
    ~Loader() { unloadLib();}

    T *getInstance() { return _lib;}
    void loadLib(std::pair<std::string, std::string> Lib)
    {
        unloadLib();
        _handle = dlopen(Lib.first.c_str(), RTLD_NOW);
        if (!_handle)
            throw LibError("Invalid Lib");
        void *symbol = dlsym(_handle, sym_to_find(Lib.second).c_str());
        if (!symbol)
            throw LibError("Incompatible Lib");
        _lib = reinterpret_cast<T *(*)()>(symbol)();
    }
    std::string sym_to_find(std::string path) {
        std::string sym = "create_" + path + "_lib";
        return sym;
    }
    void unloadLib()
    {
        if (_handle)
            dlclose(_handle);
        _handle = nullptr;
        delete _lib;
        _lib = nullptr;
    }
};
