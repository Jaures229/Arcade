#include "include/Core.hpp"
#include <ncurses.h>

// void engine (int ac, char **av)
// {
//     Core::Core core;
//     core.init(ac, av);
//     // core.launchLib(core.SDL);
//     // core.launchGame (core.PACMAN);
//     // Graphical::IGraphic * lib = core.getGraphicalLib();
//     // Games::IGame * game = core.getGamelib();
//     // while (1) {
//     //     lib->launch(game);
//     // }
// }

int main (int ac, char **av)
{
    core::Core c;
    try {
        c.init(ac, av);
        c.Laucher();
    } catch(ArgError &e) {
        std::cerr << e.what() << '\n';
        return 84;
    } catch(LibError &e) {
        std::cerr << e.what() << '\n';
        return 84;
    }
}
