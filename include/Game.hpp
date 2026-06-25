#ifndef GAME
    #define GAME
    #pragma once
    #include <string>
    #include <iostream>
    #include <fstream>
    #include <cstring>
    #include <vector>
    #include "IGraphic.hpp"

namespace Graphical {

    class IGraphic;
}

namespace Games {

    class IGame {

        public:
            virtual void logic(Graphical::IGraphic *graph) = 0;
            virtual int getExitMode() = 0;
            virtual void setExitMode(int value) = 0;
            virtual void setParams(Graphical::IGraphic *graph) = 0;
            virtual void setName(const std::string name) = 0;
            virtual ~IGame() = default;
    };

    class AGame : public IGame {

        public:
            void logic(Graphical::IGraphic *graph) {
                (void)graph;
            };
            int getExitMode() = 0;
            void setParams(Graphical::IGraphic *graph) = 0;
            void setExitMode(int value) = 0;
            void setName(const std::string name) = 0;
            virtual ~AGame() = default;

    };
}
#endif