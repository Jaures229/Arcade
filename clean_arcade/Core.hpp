// #pragma once

// #include "Game.hpp"
// #include "Graphic.hpp"
// #include "Loader.hpp"
// #include <map>
// #include <vector>
// //#include "HighScore.hpp"
// #include "Exception.hpp"

// namespace Core
// {
//     class Menu : public Games::IGame {
//         private:
//             //sdt::vector = NULL;
//         public:
//             Menu(){
//                 LoadMap("menu.txt");
//             }
//             ~Menu(){}
//             void logic(Graphical::IGraphic *graph);
//             int line_map(std::string filename);
//             char **LoadMap(std::string filename);
//             void GameLogic(Graphical::IGraphic *graph); //fonction prenant en paramètre un enum déterminant la librairie d'affichage du jeu
//             //void displayMenu();
//             char **getMap() const;            
//     };

//     class Core
//     {
//         private:
//             Loader<Graphical::IGraphic> _display;
//             Loader<Games::IGame> _game;
//             std::vector<std::pair<std::string, std::string>> listGraphLib {
//                 {"./lib/arcade_ncurses.so", "ncurses"},
//                 {"./lib/arcade_sdl2.so", "sdl"},
//                 {"./lib/arcade_sfml.so", "sfml"}
//             };
//             std::vector<std::pair<std::string, std::string>> listGameLib {
//                 {"./lib/arcade_menu.so", "menu"},
//                 {"./lib/arcade_snake.so", "snake"},
//                 {"./lib/arcade_pacman.so", "pacman"}
//             };
//             Graphical::IGraphic *_lib;
//             Games::IGame *_gm;
//             bool isRunning;
//             bool isMenu;
//             int index;
//             int MaxLib;
//         public:
//             Core(){
//                 bool isRunning = false;
//                 bool isMenu = false;
//                 int index = 0;
//                 int MaxLib = 3;
//             }
//             ~Core(){}
//             void init(int ac, char **av);
//             void launcher();
//             void switchLib() {
//                 index++;
//                 if (index > MaxLib - 1) {
//                     index = 0;
//                 }
//                 _display.loadLib(listGraphLib[index]);
//             }
//             void go_back_menu() {
//                 if (isMenu == false) {
//                     _game.loadLib(listGameLib[0]);
//                 } else {
//                     return;
//                 }
//             }
//             std::pair<std::string, std::string> return_lib_from_arg(const std::string arg) {
//                 for (const auto &pair : this->listGraphLib ) {
//                     if (pair.first == arg) {
//                         return pair;
//                     }
//                 }
//             }
//             int find_lib_index(std::pair<std::string, std::string> lib) {
//                 int id = 0;
//                 for (const auto &pair : this->listGraphLib ) {
//                     if (pair.first == lib.first) { 
//                         return id;
//                     }
//                     id++;
//                 }
//             }
//         };
// }


// void Core::Core::init(int ac, char **av) {
//     if (ac != 2) {
//         throw ArgError("Wrong number of arguments");
//     }
//     _display.loadLib(return_lib_from_arg(av[1]));
//     index = find_lib_index(return_lib_from_arg(av[1]));
//     _game.loadLib(listGameLib[0]);
//     isMenu = true;
//     _display.getInstance()->launch(_game.getInstance());
//     //set the menu datas
// }

// void Core::Core::launcher() {
//     isRunning = true;
//     while (isRunning == true) {
//         auto input = _display.getInstance()->getChar();
//         switch (input) {
//             case 'E':
//                 isRunning = false;
//                 break;
//             case 'L':
//                 switchLib();
//                 break;
//             case 'S':
//                 _game.loadLib(listGameLib[1]);
//                 break;
//             case 'P':
//                 _game.loadLib(listGameLib[2]);
//                 break;
//             case 'B':
//                 go_back_menu();
//                 break;
//         }
//         _display.getInstance()->launch(_game.getInstance());
//     }
// }
