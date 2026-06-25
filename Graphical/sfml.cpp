#include "../include/sfml.hpp"

extern "C" {
    Graphical::IGraphic * create_sfml_lib()
    {
        return new Graphical::Sfml;
    }
}
