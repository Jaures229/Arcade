#include "../include/sdl.hpp"

extern "C" {
    Graphical::IGraphic * create_sdl_lib () {
        return new Graphical::Sdl;
    }
}

Graphical::Sdl::Sdl()
{
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        printf("error initializing SDL: %s\n", SDL_GetError());
    }
    window = SDL_CreateWindow("GAME", // creates a window
                                        SDL_WINDOWPOS_CENTERED,
                                       SDL_WINDOWPOS_CENTERED,
                                       1920, 1080, SDL_WINDOW_RESIZABLE);
    
    render = SDL_CreateRenderer(window, -1, render_flags);
    window_surface = SDL_GetWindowSurface(window);

    if(!window_surface)
    {
        std::cout << "Failed to get the surface from the window\n";
        std::cout << "SDL2 Error: " << SDL_GetError() << "\n";
        return;
        //return -1;
    }
   initialize();

    // PacmanSurface = IMG_Load("Graphical/pacman/pacman.png");
    // if (PacmanSurface == nullptr) {
    //     std::cerr << "Image loading failed: " << IMG_GetError() << std::endl;
    //     //SDL_DestroyRenderer(renderer);
    //     //SDL_DestroyWindow(window);
    //     IMG_Quit();
    //     SDL_Quit();
    //     exit(0);
    // }
}

Graphical::Sdl::~Sdl()
{
    SDL_DestroyRenderer(render);
}

void Graphical::Sdl::launch(Games::IGame *game)
{
    setGame(game);
    init(game);
}

char Graphical::Sdl::getChar_t()
{
    if (e.type == SDL_KEYDOWN) {
        if (e.key.keysym.sym == SDLK_UP) {
            //std::cout << "upp";
            return 'U';
        } if (e.key.keysym.sym == SDLK_DOWN) {
            return 'D';
        } if (e.key.keysym.sym == SDLK_LEFT) {
            return 'L';
        } if (e.key.keysym.sym == SDLK_RIGHT) {
            return 'R';
        } if (e.key.keysym.sym == SDLK_ESCAPE) {
            return 'Q';
        } if (e.key.keysym.sym == SDLK_p) {
            return 'P';
        } if (e.key.keysym.sym == SDLK_s) {
            return 'S';
        }
        //if (e.key.keysym.sym == )
    }
    return ' ';
}

void Graphical::Sdl::init(Games::IGame *game)
{
    //setGame(game);
    std::cout << game->getExitMode();
    while (game->getExitMode() != 0) {
        while (SDL_PollEvent(&e) != 0) {
           switch(e.type) {
            case SDL_QUIT:
                close();
                break;
            }
            if (getChar_t()) {
                game->logic(this);
                //break;
            }
        }
        game->logic(this);
        SDL_RenderPresent(render); 
        SDL_RenderClear(render);
        //usleep(70000);
    }
    close();
}

void Graphical::Sdl::drawRect(const char c, std::pair<float, float>pos, std::pair<float, float>size)
{

}

void Graphical::Sdl::drawSprite(const char c, std::pair<float, float> pos, std::pair<float, float> size, std::pair<int, int>grid_pos)
{
    int a = 17;
    int b = 17;
    if (c == 'P') {
        rec.x = pos.first * a;
        rec.y = pos.second * a;
        rec.w = size.first * 2;
        rec.h = size.second * 2;
        
        //SDL_RenderClear(render);
        //SDL_RenderPresent(render);
        SDL_RenderCopy(render, pacman_image, nullptr, &rec);
    } else if (c == '#') {
        SDL_Rect rect;
        rect.x = pos.first * a;
        rect.y = pos.second * a;
        rect.w = size.first * 2;
        rect.h = size.second *2;
        // Set render color to blue ( rect will be rendered in this color )
        SDL_SetRenderDrawColor(render, 0, 0, 255, 255);

        // Render rect
        SDL_RenderFillRect(render, &rect);
        SDL_SetRenderDrawColor(render, 0, 0, 0, 0);
        SDL_RenderDrawRect(render, &rect);
        //SDL_RenderPresent(render);
    } else if (c == '.') {
        SDL_Rect rect;
        rect.x = pos.first * a;
        rect.y = pos.second * a;
        rect.w = 5;
        rect.h = 5;
        // Set render color to blue ( rect will be rendered in this color )
        SDL_SetRenderDrawColor(render, 234, 130, 229, 1);

        // Render rect
        SDL_RenderFillRect(render, &rect);
        SDL_SetRenderDrawColor(render, 0, 0, 0, 0);
        SDL_RenderDrawRect(render, &rect);
        //SDL_RenderPresent(render);
    } else if (c == 'B') {

        red_rect.x = pos.first * a;
        red_rect.y = pos.second * a;
        red_rect.w = size.first * 2;
        red_rect.h = size.second * 2;
        
        //SDL_RenderClear(render);
        //SDL_RenderPresent(render);
        SDL_RenderCopy(render, red_image, nullptr, &red_rect);   
    }  else if (c == 'I') {

        pink_rect.x = pos.first * a;
        pink_rect.y = pos.second * a;
        pink_rect.w = size.first * 2;
        pink_rect.h = size.second * 2;
        
        //SDL_RenderClear(render);
        //SDL_RenderPresent(render);
        SDL_RenderCopy(render, pink_image, nullptr, &pink_rect);   
    } else if (c == 'Y') {

        yellow_rect.x = pos.first * a;
        yellow_rect.y = pos.second * a;
        yellow_rect.w = size.first * 2;
        yellow_rect.h = size.second * 2;
        
        //SDL_RenderClear(render);
        //SDL_RenderPresent(render);
        SDL_RenderCopy(render, yellow_image, nullptr, &yellow_rect);   
    } else if (c == 'R') {

        blue_rect.x = pos.first * a;
        blue_rect.y = pos.second * a;
        blue_rect.w = size.first * 2;
        blue_rect.h = size.second * 2;
        
        //SDL_RenderClear(render);
        //SDL_RenderPresent(render);
        SDL_RenderCopy(render, blue_image, nullptr, &blue_rect);   
    } 
}

void Graphical::Sdl::drawText(const std::string& text, std::pair<int, int>pos, std::pair<int, int>size)
{

}

void Graphical::Sdl::setSprites(char c, const std::string& sprite)
{

}

void Graphical::Sdl::setRect(char c, const std::string& sprite)
{

}

void Graphical::Sdl::initialize(void)
{
    PacmanSurface = IMG_Load("Graphical/pacman/pacman.png");
    if (PacmanSurface == nullptr) {
        std::cerr << "Image loading failed: " << IMG_GetError() << std::endl;
        //SDL_DestroyRenderer(renderer);
        //SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        exit(0);
    }
    pacman_image = SDL_CreateTextureFromSurface(render, PacmanSurface);

    redSurface = IMG_Load("Graphical/pacman/red.png");
    if (redSurface == nullptr) {
        std::cerr << "Image loading failed: " << IMG_GetError() << std::endl;
        //SDL_DestroyRenderer(renderer);
        //SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        exit(0);
    }
    red_image = SDL_CreateTextureFromSurface(render, redSurface);

    blueSurface = IMG_Load("Graphical/pacman/green.png");
    if (blueSurface == nullptr) {
        std::cerr << "Image loading failed: " << IMG_GetError() << std::endl;
        //SDL_DestroyRenderer(renderer);
        //SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        exit(0);
    }
    blue_image = SDL_CreateTextureFromSurface(render, blueSurface);


    yellowSurface = IMG_Load("Graphical/pacman/yellow.png");
    if (yellowSurface == nullptr) {
        std::cerr << "Image loading failed: " << IMG_GetError() << std::endl;
        //SDL_DestroyRenderer(renderer);
        //SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        exit(0);
    }
    yellow_image = SDL_CreateTextureFromSurface(render, yellowSurface);


    pinkSurface = IMG_Load("Graphical/pacman/pink.png");
    if (pinkSurface == nullptr) {
        std::cerr << "Image loading failed: " << IMG_GetError() << std::endl;
        //SDL_DestroyRenderer(renderer);
        //SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        exit(0);
    }
    pink_image = SDL_CreateTextureFromSurface(render, pinkSurface);
}

void Graphical::Sdl::close()
{
    exit(0);
}

void Graphical::Sdl::setGame(Games::IGame *game_t)
{
    game_lib = game_t;
}
