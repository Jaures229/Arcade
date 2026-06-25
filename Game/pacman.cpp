#include "../include/pacman.hpp"

extern "C" {
    Games::IGame * create_pacman_lib ()
    {
        return new Games::Pacman;
    }
}


struct Node {
    int x, y;   // Position of the node
    int g, h, f; // Costs for A* algorithm

    Node(int x, int y) : x(x), y(y), g(0), h(0), f(0) {}

    bool operator<(const Node& other) const {
        return f > other.f; // Compare f-values for priority queue
    }
};

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Function to check if a position is within the grid
bool isValid(int x, int y, int rows, int cols) {
    return x >= 0 && x < cols && y >= 0 && y < rows;
}

std::vector<Node> findPath(int start_x, int start_y, int goal_x, int goal_y, std::vector<std::string>& map) {
    int rows = map.size();
    int cols = map[0].size();

    std::priority_queue<Node> openSet;
    std::vector<std::vector<Node>> nodes(rows, std::vector<Node>(cols, Node(0, 0)));
    std::vector<std::vector<bool>> closedSet(rows, std::vector<bool>(cols, false));

    Node start(start_x, start_y);
    Node goal(goal_x, goal_y);

    openSet.push(start);

    while (!openSet.empty()) {
        Node current = openSet.top();
        openSet.pop();

        closedSet[current.y][current.x] = true;

        if (current.x == goal.x && current.y == goal.y) {
            // Reconstruct path
            std::vector<Node> path;
            while (!(current.x == start.x && current.y == start.y)) {
                path.push_back(current);
                current = nodes[current.y][current.x];
            }
            path.push_back(start); // Add start node
            std::reverse(path.begin(), path.end()); // Reverse path to get correct order
            return path;
        }

        // Generate neighbors
        std::vector<std::pair<int, int>> directions = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
        for (const auto& dir : directions) {
            int newX = current.x + dir.first;
            int newY = current.y + dir.second;

            if (isValid(newX, newY, rows, cols) && !closedSet[newY][newX] && (map[newY][newX] == ' ' || map[newY][newX] == '.')) {
                int newG = current.g + 1;
                int newH = heuristic(newX, newY, goal.x, goal.y);
                int newF = newG + newH;

                if (nodes[newY][newX].f == 0 || newF < nodes[newY][newX].f) {
                    nodes[newY][newX].x = current.x;
                    nodes[newY][newX].y = current.y;
                    nodes[newY][newX].g = newG;
                    nodes[newY][newX].h = newH;
                    nodes[newY][newX].f = newF;
                    openSet.push(Node(newX, newY));
                }
            }
        }
    }

    return {}; // No path found
}

Games::Pacman::Pacman()
{
    LoadMap("map/pacman_map.txt");
}

Games::Pacman::~Pacman()
{
    int i = 0;
    while (i < line)
    {
        map[i].clear();
        i++;
    }
    map.clear();
}

int Games::Pacman::line_map (std::string filename)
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

std::vector<std::string> Games::Pacman::LoadMap (std::string filename)
{
    int i = 0;
    long unsigned int j = 0;
    line = line_map (filename);
    std::string buff;
    std::string buf;
    std::ifstream readMap (filename);
    std::ifstream readM (filename);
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

void Games::Pacman::logic (Graphical::IGraphic * graph)
{
    for (int i = 0; i < line; i++) {
        for (int j = 0; j < cols; j++) {
            //graph->drawSprite(map[i][j], {j, i}, {10, 10}, {10, j});
            graph->drawSprite(map[i][j], {j, i}, {10, 10}, {30, j});
        }
    }
    get_player_pos(map);
    get_enemy_pos();
    ChasePlayer();
    manage_game(graph->getChar_t(), graph);    
}

std::vector<std::string> Games::Pacman::getMap () const 
{
    return (map);
}

int GetMapWidth(char** map)
{
    if (map == nullptr) {
        return 0;
    }
    int width = 0;
    while (map[0][width] != '\0') {
        width++;
    }
    return width;
}

int GetMapHeight(char** map)
{
    if (map == nullptr) {
        return 0;
    }
    int height = 0;
    while (map[height] != nullptr) {
        height++;
    }
    return height;
}

void Games::Pacman::get_player_pos(std::vector<std::string> map)
{
    for (int i = 0; i < line; i++) {
        for (int j = 0; j < cols; j++) {
            if (map[i][j] == 'P') {
                y = i;
                x = j;
            }
        }
    }
    return;
}

void Games::Pacman::get_enemy_pos()
{
    int i = 0;
    int j = 0;

    for (i = 0; i < line; i++) {
        for (j = 0; j < cols; j++) {
            if (map[i][j] == 'B') {
                B_y = i;
                B_x = j;
            } if (map[i][j] == 'R') {
                R_x = j;
                R_y = i;
            } if ((map[i][j] == 'I')) {
                P_x = j;
                P_y = i;
            } if ((map[i][j] == 'Y')) {
                Y_x = j;
                Y_y = i;
            } 
        }
    }
    return;
}

void Games::Pacman::manage_game(char ch, Graphical::IGraphic * graph)
{
    if (is_game_over == true) {
        setExitMode(1);
        manage_score_save();
        graph->close();
        is_game_over = false;
        usleep(100);
        exit(0);
    }
    if (ch == 'U') {
        facing = UP;
    } else if (ch == 'D') {
        facing = DOWN;
    } else if (ch == 'R') {
        facing = RIGHT;
    } else if (ch == 'L') {
        facing = LEFT;
    } //if (ch == "")
    int new_y = y;
    int new_x = x;
       switch (facing) {
    case UP:
        new_y = (y - 1 + 39) % 39;
        if (map[new_y][x] == ' ') {
            std::swap(map[y][x], map[new_y][x]); // Swap 'P' with space
            y = new_y;
        } if (map[new_y][x] == '.') {
            map[y][x] = ' ';
            map[new_y][x] = 'P';
            y = new_y;
            score += 1;
        }
        break;
    case DOWN:
        new_y = (y + 1) % 39;
        if (map[new_y][x] == ' ') {
            std::swap(map[y][x], map[new_y][x]); // Swap 'P' with space
            y = new_y;
        } if (map[new_y][x] == '.') {
            map[y][x] = ' ';
            map[new_y][x] = 'P';
            y = new_y;
            score += 1;
        }
        break;
    case LEFT:
        new_x = (x - 1 + 75) % 75;
        if (map[y][new_x] == ' ') {
            std::swap(map[y][x], map[y][new_x]); // Swap 'P' with space
            x = new_x;
        } if (map[y][new_x] == '.') {
            map[y][x] = ' ';
            map[y][new_x] = 'P';
            x = new_x;
            score += 1;
        }
        break;
    case RIGHT:
        new_x = (x + 1) % 75;
        if (map[y][new_x] == ' ') {
            std::swap(map[y][x], map[y][new_x]); // Swap 'P' with space
            x = new_x;
        } if (map[y][new_x] == '.') {
            map[y][x] = ' ';
            map[y][new_x] = 'P';
            x = new_x;
            score += 1;
        }
        break;
    }
   // }

}

void Games::Pacman::ChasePlayer_Blinky() {
     // Find path from Blinky's position to player's position
    //std::vector<Node> path = findPath(B_x, B_y, x, y, map);

    int& enemy_x = B_x;
    int& enemy_y = B_y;
    
    int dx = x - enemy_x;
    int dy = y - enemy_y;

    int next_x = enemy_x + ((dx > 0) ? 1 : (dx < 0) ? -1 : 0);
    int next_y = enemy_y + ((dy > 0) ? 1 : (dy < 0) ? -1 : 0);

    if (map[next_y][next_x] == 'P') {
        map[enemy_y][enemy_x] = ' ';
        map[next_y][next_x] = 'B';
        is_game_over = true;
    }
    else if (map[next_y][next_x] == ' ' || map[next_y][next_x] == '.' || map[next_y][next_x] == 'P') {
        std::swap(map[enemy_y][enemy_x], map[next_y][next_x]);
        std::swap(enemy_x, next_x);
        std::swap(enemy_y, next_y);
    } else {
        bool found_space = false;
        for (int i = -1; i <= 1; ++i) {
            for (int j = -1; j <= 1; ++j) {
                if (i == 0 && j == 0) continue;
                int new_x = enemy_x + i;
                int new_y = enemy_y + j;
                if (map[new_y][new_x] == ' ' || map[new_y][new_x] == '.') {
                    enemy_x = new_x;
                    enemy_y = new_y;
                    found_space = true;
                    break;
                }
            }
            if (found_space) break;
        }
    }
}


void Games::Pacman::ChasePlayer_Pinky() {
    int& enemy_x = R_x;
    int& enemy_y = R_y;
    
    int dx = x - enemy_x;
    int dy = y - enemy_y;

    int next_x = enemy_x + ((dx > 0) ? 1 : (dx < 0) ? -1 : 0);
    int next_y = enemy_y + ((dy > 0) ? 1 : (dy < 0) ? -1 : 0);


    if (map[next_y][next_x] == 'P') {
        map[enemy_y][enemy_x] = ' ';
        map[next_y][next_x] = 'R';
        is_game_over = true;

    } else if (map[next_y][next_x] == ' ' || map[next_y][next_x] == '.' || map[next_y][next_x] == 'P') {
        std::swap(map[enemy_y][enemy_x], map[next_y][next_x]);
        std::swap(enemy_x, next_x);
        std::swap(enemy_y, next_y);
    } else {
        bool found_space = false;
        for (int i = -1; i <= 1; ++i) {
            for (int j = -1; j <= 1; ++j) {
                if (i == 0 && j == 0) continue;
                int new_x = enemy_x + i;
                int new_y = enemy_y + j;
                if (map[new_y][new_x] == ' ' || map[new_y][new_x] == '.') {
                    enemy_x = new_x;
                    enemy_y = new_y;
                    found_space = true;
                    break;
                }
            }
            if (found_space) break;
        }
    }
}

void Games::Pacman::ChasePlayer_Inky()
{
    int& enemy_x = Y_x;
    int& enemy_y = Y_y;

    int dx = x - enemy_x;
    int dy = y - enemy_y;

    if (dx == 0 && dy == 0) {
        is_game_over = true;
        return;
    }

    int next_x = enemy_x + ((dx > 0) ? 1 : (dx < 0) ? -1 : 0);
    int next_y = enemy_y + ((dy > 0) ? 1 : (dy < 0) ? -1 : 0);

    if (map[next_y][next_x] == 'P') {
        map[enemy_y][enemy_x] = ' ';
        map[next_y][next_x] = 'Y';
        is_game_over = true;

    } else if (map[next_y][next_x] == ' ' || map[next_y][next_x] == '.' || map[next_y][next_x] == 'P' ) {
        std::swap(map[enemy_y][enemy_x], map[next_y][next_x]);
        std::swap(enemy_x, next_x);
        std::swap(enemy_y, next_y);
    } else {
        bool found_space = false;
        for (int i = -1; i <= 1; ++i) {
            for (int j = -1; j <= 1; ++j) {
                if (i == 0 && j == 0) continue;
                int new_x = enemy_x + i;
                int new_y = enemy_y + j;
                if (map[new_y][new_x] == ' ' || map[new_y][new_x] == '.') {
                    enemy_x = new_x;
                    enemy_y = new_y;
                    found_space = true;
                    break;
                }
            }
            if (found_space) break;
        }
    }
}

void Games::Pacman::ChasePlayer_Clyde() {
    int& enemy_x = P_x;
    int& enemy_y = P_y;


    int dx = x - enemy_x;
    int dy = y - enemy_y;

    if (dx == 0 && dy == 0) {
        is_game_over = true;
        return;
    }

    int next_x = enemy_x + ((dx > 0) ? 1 : (dx < 0) ? -1 : 0);
    int next_y = enemy_y + ((dy > 0) ? 1 : (dy < 0) ? -1 : 0);

    if (map[next_y][next_x] == 'P') {
        map[enemy_y][enemy_x] = ' ';
        map[next_y][next_x] = 'I';
        is_game_over = true;

    }else if (map[next_y][next_x] == ' ' || map[next_y][next_x] == '.' || map[next_y][next_x] == 'P') {
        std::swap(map[enemy_y][enemy_x], map[next_y][next_x]);
        std::swap(enemy_x, next_x);
        std::swap(enemy_y, next_y);
    } else {
        bool found_space = false;
        for (int i = -1; i <= 1; ++i) {
            for (int j = -1; j <= 1; ++j) {
                if (i == 0 && j == 0) continue;
                int new_x = enemy_x + i;
                int new_y = enemy_y + j;
                if (map[new_y][new_x] == ' ' || map[new_y][new_x] == '.') {
                    enemy_x = new_x;
                    enemy_y = new_y;
                    found_space = true;
                    break;
                }
            }
            if (found_space) break;
        }
    }
}

void Games::Pacman::ChasePlayer()
{
    ChasePlayer_Blinky();
    ChasePlayer_Pinky();
    ChasePlayer_Inky();
    ChasePlayer_Clyde();
}

void Games::Pacman::manage_score_save()
{
    std::ifstream infile("score/pacman_score.txt");
    if (!infile.good()) {
        // File does not exist, so create it and write to it
        std::ofstream outfile("score/pacman_score.txt");
        outfile << _player_name << ":" << score << std::endl;
        outfile.close();
    } else {
        std::ofstream outfile("score/pacman_score.txt", std::ios_base::app);
        outfile << _player_name << ":" << score << std::endl;
        outfile.close();
    }
}

void Games::Pacman::manage_game_input(void)
{

}

void Games::Pacman::setParams(Graphical::IGraphic *graph)
{

}

void Games::Pacman::setExitMode(int value)
{
    exitMode = value;
}

void Games::Pacman::setName(const std::string name)
{
    player_name = name;
}

int Games::Pacman::getExitMode()
{
    return exitMode;
}

