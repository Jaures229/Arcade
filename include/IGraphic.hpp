#ifndef GRAPHIQUES_HPP
    #define GRAPHIQUES_HPP
    #pragma once
    #include <string>
    #include <iostream>
    #include "Game.hpp"
    #include <unistd.h>
    #include <ncurses.h>
    #include <map>

// namespace Graphical {

//     class IGraphic {

//         public:
//             IGraphic();
//             virtual void drawSprite(const char c, std::pair<float, float> pos, std::pair<float, float> size, std::pair<int, int>grid_pos) = 0;
//             virtual void drawRect(const char c, std::pair<float, float>pos, std::pair<float, float>size) = 0;
//             virtual void drawText(const std::string& text, std::pair<int, int>pos, std::pair<int, int>size) = 0;
//             virtual void launch(Games::IGame *game) = 0;
//             virtual void setSprites(char c, const std::string& sprite) = 0;
//             virtual void setRect(char c, const std::string& sprite) = 0;
//             virtual char getChar_t() = 0;
//             virtual ~IGraphic() = default;

//     };

//     class AGraphic : public IGraphic {
        
//         public:
//             AGraphic();
//             void drawSprite(const char c, std::pair<float, float> pos, std::pair<float, float> size, std::pair<int, int>grid_pos) = 0;
//             void drawRect(const char c, std::pair<float, float>pos, std::pair<float, float>size) = 0;
//             void drawText(const std::string& text, std::pair<int, int>pos, std::pair<int, int>size) = 0;
//             void launch(Games::IGame *game) = 0;
//             void setSprites(char c, const std::string& sprite) = 0;
//             void setRect(char c, const std::string& sprite) = 0;
//             char getChar_t() = 0;
//             virtual ~AGraphic() = default;

//     };

//}

namespace Games {

    class IGame;

}

namespace Graphical {

    class IGraphic {

        public:
            virtual void drawSprite(const char c, std::pair<float, float> pos, std::pair<float, float> size, std::pair<int, int>grid_pos) = 0;
            virtual void drawRect(const char c, std::pair<float, float>pos, std::pair<float, float>size) = 0;
            virtual void drawText(const std::string& text, std::pair<int, int>pos, std::pair<int, int>size) = 0;
            virtual void launch(Games::IGame *game_t) = 0;
            virtual void setSprites(char c, const std::string& sprite) = 0;
            virtual void setRect(char c, const std::string& sprite) = 0;
            virtual void setGame(Games::IGame *game) = 0;
            virtual char getChar_t() = 0;
            virtual void close() = 0;
            virtual ~IGraphic() = default;

    };

    class AGraphic : public IGraphic {

        protected:
            Games::IGame *game;
            int pressed;
        
        public:
            void drawSprite(const char c, std::pair<float, float> pos, std::pair<float, float> size, std::pair<int, int> grid_pos) = 0;
            void drawRect(const char c, std::pair<float, float>pos, std::pair<float, float>size) = 0;
            void drawText(const std::string& text, std::pair<int, int>pos, std::pair<int, int>size) = 0;
            void launch(Games::IGame *game_t) = 0;
            void setSprites(char c, const std::string& sprite) = 0;
            void setRect(char c, const std::string& sprite) = 0;
            void setGame(Games::IGame *game_t) {
                game = game_t;
            }
            void close() = 0;
            char getChar_t() = 0;
            virtual ~AGraphic() = default;
    };
}

#endif
