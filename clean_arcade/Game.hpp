#pragma once
//#include "../../Graphics/include/Graphic.hpp"
#include "Graphic.hpp"

namespace Graphical {

    class IGraphic;

}

namespace Games {

    class IGame {

        public:
            virtual void logic(Graphical::IGraphic *graph) = 0;
            virtual ~IGame() = default;

    };

    class AGame : public IGame {

        public:
            void logic(Graphical::IGraphic *graph) {
                (void)graph;
            };
            virtual ~AGame() = default;

    };

}