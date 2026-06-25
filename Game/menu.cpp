/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-arcade-jaures.agossou
** File description:
** menu
*/

#include "../include/Core.hpp"


extern "C" {
    Games::IGame * create_menu_lib ()
    {
        return new core::Menu;
    }
}

core::Menu::Menu()
{
    LoadMap("map/menu.txt");
}

int core::Menu::line_map(std::string filename)
{
    std::string buff;
    int len = 0;
    std::ifstream readMap (filename);
    while (getline(readMap, buff)) {
        len++;
    }
    return (len);
}

std::vector<std::string> core::Menu::LoadMap(std::string filename)
{
    line = line_map (filename);
    std::string buff;
    std::string buf;
    std::ifstream readMap (filename);
    std::ifstream readM (filename);
    int i = 0;
    long unsigned int j = 0;
    getline(readM, buf);
    cols = buf.length();
    while (getline(readMap, buff))
    {
        map.push_back(buff);
        i++;
    }
    readMap.close();
    readM.close();
    return (map);
}

// std::vector<std::string> core::Menu::getMap () const
// {
//     return (map);
// }

void core::Menu::logic(Graphical::IGraphic *graph)
{
    for (int i = 0; i < line; i++) {
        for (int j = 0; j < cols; j++) {
            graph->drawSprite(map[i][j], {j, i}, {10, 10}, {65, j});
        }
    }
    if (graph->getChar_t() == 'Q') {
        setExitMode(0);
    } if (graph->getChar_t() == 'S') {
        menu_game.loadLib(listGameLib[1]);
        setExitMode(1);
        graph->setGame(menu_game.getInstance());
    } else if (graph->getChar_t() == 'P') {
        menu_game.loadLib(listGameLib[2]);
        setExitMode(1);
        graph->setGame(menu_game.getInstance());
    }
    // else if (graph->getChar_t() == 'N') {

    // }
}

void core::Menu::setParams(Graphical::IGraphic *graph)
{
    lib_t = graph;   
}

void core::Menu::setExitMode(int value)
{
    exitMode = value;
}

void core::Menu::setName(const std::string name)
{
    userName = name;
}

int core::Menu::getExitMode()
{
    return exitMode;
}

