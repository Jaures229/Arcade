#ifndef CORE
    #define CORE
    #include "ncurses.hpp"
    #include "pacman.hpp"
    #include "sfml.hpp"
    #include "sdl.hpp"
    #include "snake.hpp"
    #include <dlfcn.h>
    #include "Game.hpp"
    #include "IGraphic.hpp"
    #include <exception>
    #include <string>
    #include <vector>

    // class Core {
    //     private:
    //         Graphical::IGraphic * lib;
    //         Games::IGame * gam;
    //     public:
    //         enum games {PACMAN, SNAKE};
    //         enum librairie {SDL, NCURSES, SFML};
    //         Core ();
    //         ~Core ();
    //         void launchGame (games game);
    //         void launchLib (librairie libs);
    //         Graphical::IGraphic * getGraphicalLib () const;
    //         Games::IGame * getGamelib () const;
    // };

    class Error : public std::exception
    {
        protected:
            std::string errorMessage;
        public:
            Error(const std::string& message) : errorMessage(message) {}
            const char* what() const noexcept override { return errorMessage.c_str(); }
    };

    class ArgError : public Error {
        public:
            ArgError(const std::string& error) : Error(error) {}
    };

    class LibError : public Error {
        public:
            LibError(const std::string& error) : Error(error) {}
    };

    template<typename T>
class Loader
{
    private:
        void *_handle;
        T *_lib;
    public:
        Loader(){}
        Loader(std::pair<std::string, std::string> Lib) { loadLib(Lib.first); }
        ~Loader() { unloadLib();}

        T *getInstance() { return _lib;}
        void loadLib(std::pair<std::string, std::string> Lib)
        {
            unloadLib();
            _handle = dlopen(Lib.first.c_str(), RTLD_NOW);
            if (!_handle)
                throw LibError(dlerror());
            void *symbol = dlsym(_handle, sym_to_find(Lib.second).c_str());
            if (!symbol)
                throw LibError(dlerror());
            _lib = reinterpret_cast<T *(*)()>(symbol)();
        }
        std::string sym_to_find(std::string path) {
            std::string sym = "create_" + path + "_lib";
            return sym;
        }
        void unloadLib()
        {
            delete _lib;
            _lib = nullptr;
            if (_handle)
                dlclose(_handle);
            _handle = nullptr;
        }
};

namespace core {

    /// CORE
    class Core {
        protected:
            Loader<Graphical::IGraphic> _display;
            Loader<Games::IGame> _game;
            
            std::vector<std::pair<std::string, std::string>> listGraphLib {
                 {"./lib/arcade_ncurses.so", "ncurses"},
                {"./lib/arcade_sdl2.so", "sdl"},
                 {"./lib/arcade_sfml.so", "sfml"}
            };
            std::vector<std::pair<std::string, std::string>> listGameLib {
                 {"./lib/arcade_menu.so", "menu"},
                 {"./lib/arcade_snake.so", "snake"},
                 {"./lib/arcade_pacman.so", "pacman"}
            };
            bool isRunning;
            bool isMenu;
            int index;
            int MaxLib;
            enum exitVal {
                EXIT,
                NEW_LIB,
                VICTORY,
                ON_MENU
            };
        public:
            Core(){
                 bool isRunning = false;
                 bool isMenu = false;
                 int index = 0;
                 int MaxLib = 3;
            }
             std::pair<std::string, std::string> return_lib_from_arg(const std::string arg) {
                 for (const auto &pair : this->listGraphLib ) {
                     if (pair.first == arg) {
                         return pair;
                     }
                 }
             }
             int find_lib_index(std::pair<std::string, std::string> lib) {
                 int id = 0;
                 for (const auto &pair : this->listGraphLib ) {
                     if (pair.first == lib.first) { 
                         return id;
                     }
                     id++;
                 }
             }
            void init(int ac, char **av) {
                if (ac != 2) {
                    throw ArgError("Wrong number of arguments");
                }
                _display.loadLib(return_lib_from_arg(av[1]));
                index = find_lib_index(return_lib_from_arg(av[1]));
                _game.loadLib(listGameLib[0]);
                isMenu = true;
                //_display.getInstance()->launch(_game.getInstance());
            }
            void switchLib() {
                 index++;
                 if (index > MaxLib - 1) {
                     index = 0;
                 }
                 _display.loadLib(listGraphLib[index]);
                _game.getInstance()->setParams(_display.getInstance());
             }
            void go_back_menu() {
                 if (_game.getInstance()->getExitMode() != ON_MENU) {
                    _game.loadLib(listGameLib[0]);
                    _display.getInstance()->setGame(_game.getInstance());
                 } else {
                     return;
                 }
             }
            int Laucher() {
                while (_game.getInstance()->getExitMode() != 0) {
                    // auto input = _display.getInstance()->getChar_t();
                    // if (input == 'N') {
                    //     switchLib();
                    // } if (input == 'Q') {
                    //     _game.getInstance()->setExitMode(1)
                    _display.getInstance()->launch(_game.getInstance());
                    //usleep(800000);
                }
                    return 0;
            }
            ~Core(){}
    };

    class Menu : public Games::IGame, public core::Core {
        private:
        int exitMode = 1;
        int line = 0;
        int cols = 0;
        std::vector<std::string> map;
        std::string userName;

        Loader<Graphical::IGraphic> menu_display;
        Loader<Games::IGame> menu_game;
            
            std::vector<std::pair<std::string, std::string>> listGraphLib {
                 {"./lib/arcade_ncurses.so", "ncurses"},
                {"./lib/arcade_sdl2.so", "sdl"},
                 {"./lib/arcade_sfml.so", "sfml"}
            };
            std::vector<std::pair<std::string, std::string>> listGameLib {
                 {"./lib/arcade_menu.so", "menu"},
                 {"./lib/arcade_snake.so", "snake"},
                 {"./lib/arcade_pacman.so", "pacman"}
            };
        
        // lib
        Graphical::IGraphic *lib_t;
        Games::IGame *game;
        std::string name;
        public:
        ~Menu(){}
        void logic(Graphical::IGraphic* graphic);
        int getExitMode();

        void setExitMode(int value);

        void setParams(Graphical::IGraphic* graphic);

        void setName(const std::string name);
        int line_map(std::string filename);
        std::vector<std::string> LoadMap(std::string filename);
        Menu();

        void get_menu_game() {
            menu_game = _game;
        }
        void get_menu_lib() {
            menu_display = _display;
        }
    };
}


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
//         auto input = _display.getInstance()->getChar_t();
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

#endif
