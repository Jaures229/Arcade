#ifndef NCURSES_G
    #define NCURSES_G
    #include "IGraphic.hpp"
    #include <ncurses.h>
    #include "Game.hpp"
    namespace Graphical
    {
        class Ncurses : public Graphical::AGraphic {
            private:
            Graphical::IGraphic *lib_t;
            Games::IGame *game_lib;
            std::string name;

            // Loader<Graphical::IGraphic> current_display;
            // Loader<Games::IGame> current_game;
            public:
                Ncurses();
                ~Ncurses();
                void drawSprite(const char c, std::pair<float, float> pos, std::pair<float, float> size, std::pair<int, int> grid_pos);
                void drawRect(const char c, std::pair<float, float>pos, std::pair<float, float>size);
                void drawText(const std::string& text, std::pair<int, int>pos, std::pair<int, int>size);
                void launch(Games::IGame *game_t);
                void setSprites(char c, const std::string& sprite);
                void setRect(char c, const std::string& sprite);
                void setGame(Games::IGame *game_t);
                void close();
                char getChar_t();

        };
    }

#endif