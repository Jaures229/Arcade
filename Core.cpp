/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-arcade-jaures.agossou
** File description:
** Core
*/

#include "include/Core.hpp"

// Core::Core ()
// {

// }

// Core::~Core ()
// {

// }

// void Core::launchLib (Core::librairie libs)
// {
//     if (libs == librairie::NCURSES)
//     {
//         void * handle;
//         Graphical::IGraphic * (*get_lib)();
//         char * error;
//         handle = dlopen("lib/arcade_ncurses.so", RTLD_LAZY);
//         if (!handle)
//         {
//             fprintf(stderr, "%s\n", dlerror());
//             exit(84);
//         }
//         dlerror();

//         get_lib = (Graphical::IGraphic * (*)()) dlsym(handle, "create_ncurses_lib");

//         error = dlerror();
//         if (error != NULL) {
//             fprintf(stderr, "%s\n", error);
//             exit(84);
//         }
//         lib = get_lib();
//         //dlclose(handle);
//     } if (libs == librairie::SDL)
//     {
//         void * handle;
//         Graphical::IGraphic * (*get_lib)();
//         char * error;
//         handle = dlopen("lib/arcade_sdl2.so", RTLD_LAZY);
//         if (!handle)
//         {
//             fprintf(stderr, "%s\n", dlerror());
//             exit(84);
//         }
//         dlerror();

//         get_lib = (Graphical::IGraphic * (*)()) dlsym(handle, "create_sdl_lib");

//         error = dlerror();
//         if (error != NULL) {
//             fprintf(stderr, "%s\n", error);
//             exit(84);
//         }
//         lib = get_lib();
//     }
// }

// void Core::launchGame (Core::games libs)
// {
//     if (libs == games::SNAKE)
//     {
//         void * handle;
//         Games::IGame * (*get_game)();
//         char * error;
//         handle = dlopen("lib/arcade_snake.so", RTLD_LAZY);
//         if (!handle)
//         {
//             fprintf(stderr, "%s\n", dlerror());
//             exit(84);
//         }
//         dlerror();

//         get_game = (Games::IGame * (*)()) dlsym(handle, "create_snake_lib");

//         error = dlerror();
//         if (error != NULL) {
//             fprintf(stderr, "%s\n", error);
//             exit(84);
//         }
//         gam = get_game();
//         //dlclose(handle);
//     } if (libs == games::PACMAN)
//     {
//         void * handle;
//         Games::IGame * (*get_game)();
//         char * error;
//         handle = dlopen("lib/arcade_pacman.so", RTLD_LAZY);
//         if (!handle)
//         {
//             fprintf(stderr, "%s\n", dlerror());
//             exit(84);
//         }
//         dlerror();

//         get_game = (Games::IGame * (*)()) dlsym(handle, "create_pacman_lib");

//         error = dlerror();
//         if (error != NULL) {
//             fprintf(stderr, "%s\n", error);
//             exit(84);
//         }
//         gam = get_game();
//         //dlclose(handle);
//     }
// }

// Graphical::IGraphic * Core::getGraphicalLib() const
// {
//     return lib;
// }

// Games::IGame * Core::getGamelib () const
// {
//     return gam;
// }