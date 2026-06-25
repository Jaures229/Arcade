/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-arcade-jaures.agossou
** File description:
** ncurses
*/

#include "../include/ncurses.hpp"

extern "C" {
    Graphical::IGraphic *create_ncurses_lib () {
        return new Graphical::Ncurses;
    }
}

Graphical::Ncurses::Ncurses()
{
    initscr();
    start_color();
    init_pair(1, COLOR_BLUE, COLOR_BLACK);
    init_pair(2, COLOR_CYAN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_RED, COLOR_BLACK);
    //init_pair(5, COLOR_, COLOR_BLACK);
    keypad(stdscr, TRUE);
    noecho();
    nodelay(stdscr, TRUE);
    cbreak ();
    curs_set(0);
}

Graphical::Ncurses::~Ncurses()
{
    
}

void Graphical::Ncurses::drawSprite(const char c, std::pair<float, float> pos, std::pair<float, float> size, std::pair<int, int>grid_pos)
{

    size.first = 0;
    size.second = 0;
    grid_pos.second = 0;
    
    if (c == '#' || c == '+') {
        attron(COLOR_PAIR(2));
        mvprintw(pos.second, pos.first + grid_pos.first, "%c", c);
    } else if (c == '.') {
        attron(COLOR_PAIR(1));
        mvprintw(pos.second, pos.first + grid_pos.first, "%c", c);
    } else if (c == 'P') {
        attron(COLOR_PAIR(3));
        mvprintw(pos.second, pos.first + grid_pos.first , "%c", c);
    } else if (c == 'B' || c == 'Y' || c == 'I' || c == 'R' || c == '-' || c == '|') {
        attron(COLOR_PAIR(4));
        mvprintw(pos.second, pos.first  + grid_pos.first, "%c", c);
    } else {
        attroff(COLOR_PAIR(1));
        attroff(COLOR_PAIR(2));
        //addch(ACS_BLOCK);
        mvprintw(pos.second, pos.first + grid_pos.first, "%c", c);
    }
}

void Graphical::Ncurses::drawText(const std::string& text, std::pair<int, int>pos, std::pair<int, int>size)
{
    size.first = 0;
    size.second = 0;
    mvprintw(pos.second, pos.first, text.c_str());
}

void Graphical::Ncurses::setSprites(char c, const std::string& sprite)
{
    sprite.c_str() + c;
}

void Graphical::Ncurses::launch(Games::IGame * game)
{
    setGame(game);
   while (game->getExitMode() != 0) {
        game_lib->logic(this);
        refresh();
        clear();
        usleep(70000);

        if (game->getExitMode() == 1) {
            close();
        }
    }
    close();
}

char Graphical::Ncurses::getChar_t()
{
    char dir;
    int ch = getch();
    if (ch == KEY_UP)
    {
        dir = 'U';
    }
    else if (ch == KEY_DOWN)
    {
        dir = 'D';
    }
    else if (ch == KEY_LEFT)
    {
        dir = 'L';
    }
    else if (ch == KEY_RIGHT)
    {
        dir = 'R';
    }
    else if (ch == 'Q') {
        dir = 'Q';
    } else if (ch == 'S') {
        dir = 'S';
    } else if (ch == 'N') {
        dir = 'N';
    } else if (ch == 'P') {
        dir = 'P';
    } else if (ch == 'M') {
        dir = 'M';
    }
    return dir;
}

void Graphical::Ncurses::drawRect(const char c, std::pair<float, float>pos, std::pair<float, float>size)
{
    pos.first = 0;
    pos.second = 0;
    size.first = 0;
    size.second = 0;
}

void Graphical::Ncurses::setRect(char c, const std::string& sprite)
{
    c = '0';
}

void Graphical::Ncurses::close()
{
    endwin();
}

void Graphical::Ncurses::setGame(Games::IGame *game_t)
{
    game_lib = game_t;
}

//void 