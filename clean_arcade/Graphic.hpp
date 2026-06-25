#ifndef GRAPHIQUES_HPP
#define GRAPHIQUES_HPP

#include <string>
#include <iostream>
//#include "../../Games/include/Game.hpp"
#include "Game.hpp"
#include <map>

namespace Games {

    class IGame;

}

namespace Graphical {

    class IGraphic {

        public:
            virtual void drawSprite(const char c, std::pair<int, int> pos, std::pair<float, float> size) = 0;
            virtual void drawText(const std::string& text, int x, int y) = 0;
            virtual void launch(Games::IGame *game) = 0;
            virtual void setSprites(char c, const std::string& sprite) = 0;
            virtual char getChar();
            virtual ~IGraphic() = default;

    };

    class AGraphic : public IGraphic {
        
        public:
            AGraphic() {}
            void drawSprite(const char c, std::pair<int, int> pos, std::pair<float, float> size) = 0;
            void drawText(const std::string& text, int x, int y) = 0;
            void launch(Games::IGame *game) = 0;
            void setSprites(char c, const std::string& sprite) = 0;
            char getChar() = 0;

    };
}



#endif
