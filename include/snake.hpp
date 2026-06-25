/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-arcade-jaures.agossou
** File description:
** snake
*/

#ifndef SNAKE_HPP_
    #define SNAKE_HPP_
    #include "Game.hpp"
    #include "string"
    #include <vector>

namespace Games
{
    class Snake : public Games::AGame {
        private:
            bool setFood = false;
            std::vector<std::string> map;
            std::vector<std::pair<int, int>> snake = {{1,1}};
            int dir_x = 1;
            int line = 0;
            int cols = 0;
            int dir_y = 0;
            char act_dir = 'R';
            int x = 0;
            int y = 0;
        public:
            Snake();
            ~Snake();
            void change_dir (char dir);
            int line_map (std::string filename);
            std::vector<std::string> LoadMap (std::string  filename);
            std::vector<std::string> getMap () const;
            void addPiece (int y, int x);
            void change_pos();
            void changeHead_pos();
            void sponeFood ();

            void logic(Graphical::IGraphic *graph);
            int getExitMode();
            void setParams(Graphical::IGraphic *graph);
            void setExitMode(int value);
            void setName(const std::string name);
    };
}
#endif