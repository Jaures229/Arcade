/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-arcade-jaures.agossou
** File description:
** snake
*/

#include "../include/snake.hpp"

extern "C" {
    Games::IGame * create_snake_lib ()
    {
        return new Games::Snake;
    }
}

Games::Snake::Snake ()
{
    LoadMap("map/map.txt");
    setFood = true;
}

Games::Snake::~Snake()
{
    int i = 0;
    while (i < line)
    {
        map[i].clear();
        i++;
    }
    map.clear();
}

int Games::Snake::line_map (std::string filename)
{
    std::string buff;
    int len = 0;
    std::ifstream readMap (filename);

    while (getline(readMap, buff))
    {
        len++;
    }
    return (len);
}

std::vector<std::string> Games::Snake::LoadMap (std::string filename)
{
    //LoadMap()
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

std::vector<std::string> Games::Snake::getMap () const
{
    return (map);
}

void Games::Snake::logic(Graphical::IGraphic * graph)
{
    int i = 0;
    int j = 0;
    while (i < line)
    {
        j = 0;
        while (j < cols)
        {
            graph->drawText((std::string)&map[i][j], {j, i}, {0, 0});
            j++;
        }
        i++;
    }  
    change_dir (graph->getChar_t());
    change_pos();
    sponeFood();
}

void Games::Snake::change_dir(char dir)
{
    if (dir == 'U' && (act_dir == 'L' || act_dir == 'R'))
    {
        dir_x = 0;
        dir_y = -1;
        act_dir = 'U';
    }
    else if (dir == 'D' && (act_dir == 'L' || act_dir == 'R'))
    {
        dir_x = 0;
        dir_y = 1;
        act_dir = 'D';
    }
    else if (dir == 'L' && (act_dir == 'U' || act_dir == 'D'))
    {
        dir_x = -1;
        dir_y = 0;
        act_dir = 'L';
    }
    else if (dir == 'R' && (act_dir == 'U' || act_dir == 'D'))
    {
        dir_x = 1;
        dir_y = 0;
        act_dir = 'R';
    }
    else {

    }
}

void Games::Snake::addPiece(int y, int x)
{
    map[y][x];
    snake.push_back({y, x});
}

void Games::Snake::changeHead_pos()
{
    snake.front().first += dir_y;
        snake.front().second += dir_x;
        char a = map[snake.front().first][snake.front().second];
        map[snake.front().first][snake.front().second] = map[snake.front().first - dir_y][snake.front().second - dir_x];
        map[snake.front().first - dir_y][snake.front().second - dir_x] = a;
}

void Games::Snake::change_pos ()
{
    long unsigned int i = 1;
    int y = snake.front().first;
    int x = snake.front().second;
    bool eat = false;
    if (map[snake.front().first + dir_y][snake.front().second + dir_x] == ' ')
    {
        changeHead_pos();
    }
    else if (map[snake.front().first + dir_y][snake.front().second + dir_x] == 'F')
    {
        eat = true;
        map[snake.front().first + dir_y][snake.front().second + dir_x] = ' ';
        changeHead_pos();
        setFood = true;
    }
    while (i < snake.size())
    {
        int a = y;
        int b = x;
        map[y][x] = '#';
        map[snake[i].first][snake[i].second] = ' ';
        y = snake[i].first;
        x = snake[i].second;
        snake[i].first = a;
        snake[i].second = b;
        i++;
    }
    if (eat == true)
    {
        addPiece(y,x);
        eat = false;
    }
}

void Games::Snake::sponeFood ()
{
    long unsigned int i = 0;
    bool set = true;
    int x = (rand() % ((cols - 2) - 2 + 1)) + 2;
    int y = (rand() % ((line - 2) - 2 + 1)) + 2;
    while (i < snake.size())
    {
        if (snake[i].first == y && snake[i].second == x)
        {
            set = false;
        }
        i++;
    }
    if (setFood == true && set == true)
    {
        map[y][x] = 'F';
        setFood = false;
    }
}

void Games::Snake::setParams(Graphical::IGraphic *graph)
{

}

void Games::Snake::setExitMode(int value)
{

}

void Games::Snake::setName(const std::string name)
{
    
}

int Games::Snake::getExitMode()
{
    return 0;
}

