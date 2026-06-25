#pragma once
#ifndef PACMAN_HPP
    #define PACMAN_HPP
    #include "Game.hpp"
    #include "string"
    #include <vector>
    #include <queue>
    #include <cmath>
    #include <iostream>
    #include <algorithm>
    #include <limits>
    #include <utility>
    #include <fstream>
    #include <iostream>
    enum Direction {UP, DOWN, LEFT, RIGHT};
    int GetMapWidth(char** map);
    int GetMapHeight(char** map);
    namespace Games
    {
        class Pacman : public Games::AGame {
            private:
                std::vector<std::string> map;
                int line = 0;
                int cols = 0;
                std::string name = "Pacman";
                int x;
                int y;
                Direction facing = RIGHT;
                int score;
                std::string player_name;
                int mapHeight = line; // Number of rows
                int mapWidth = cols;
                int B_x, B_y, R_x, R_y, Y_x, Y_y, P_x, P_y;
                bool is_game_over;
                std::string _player_name = "Anonymous";
                int exitMode = 1;
            public:
                Pacman();
                ~Pacman();
                int line_map (std::string filename);
                std::vector<std::string> LoadMap (std::string  filename);
                std::vector<std::string> getMap () const;
                void manage_score_save();
                void get_player_pos(std::vector<std::string> map);
                void manage_game(char ch, Graphical::IGraphic * graph);
                void manage_game_input(void);
                void get_enemy_pos();
                void ChasePlayer();
                void ChasePlayer_Blinky();
                void ChasePlayer_Pinky();
                void ChasePlayer_Inky();
                void ChasePlayer_Clyde();

                void logic(Graphical::IGraphic *graph);
                int getExitMode();
                void setParams(Graphical::IGraphic *graph);

                void setExitMode(int value);
                void setName(const std::string name);
        };
    }

#endif