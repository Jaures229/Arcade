#ifndef SDL_G
    #define SDL_G
    #include "IGraphic.hpp"
    #include <SDL2/SDL.h>
    #include <SDL2/SDL_image.h>
    #include <vector>
    namespace Graphical
    {
        class Sdl : public Graphical::AGraphic {
            private:
            SDL_Window *window;
            SDL_Renderer* render;
            Uint32 render_flags = SDL_RENDERER_ACCELERATED;
            SDL_Surface *window_surface;
            SDL_Event e;
            bool is_open = true;
            SDL_Texture *pacman_image;
            SDL_Texture *red_image;
            SDL_Texture *blue_image;
            SDL_Texture *yellow_image;
            SDL_Texture *pink_image;

            SDL_Surface *PacmanSurface;
            SDL_Surface *blueSurface;
            SDL_Surface *redSurface;
            SDL_Surface *yellowSurface;
            SDL_Surface *pinkSurface;
            int pac_w;
            int pac_h;
            SDL_Rect rec;
            SDL_Rect red_rect;
            SDL_Rect blue_rect;
            SDL_Rect yellow_rect;
            SDL_Rect pink_rect;

            Graphical::IGraphic *lib_t;
            Games::IGame *game_lib;
            public:
                Sdl();
                ~Sdl();
                void drawSprite(const char c, std::pair<float, float> pos, std::pair<float, float> size, std::pair<int, int> grid_pos);
                void drawRect(const char c, std::pair<float, float>pos, std::pair<float, float>size);
                void drawText(const std::string& text, std::pair<int, int>pos, std::pair<int, int>size);
                void launch(Games::IGame *game_t);
                void setSprites(char c, const std::string& sprite);
                void setRect(char c, const std::string& sprite);
                void setGame(Games::IGame *game_t);
                    //game = game_t;
                void close();
                char getChar_t();
                void init(Games::IGame *game);
                void initialize(void);
        };
    }
#endif
