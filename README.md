# Arcade Gaming Platform

Arcade is a gaming platform that allows users to choose and play games while keeping track of player scores. This repository contains the implementation of nCurses (arcade_ncurses.so), SDL2 (arcade_sdl2.so), SFML (arcade_sfml.so) graphical libraries.

## Available Games
### Implemented Games:
1. Snake (arcade_snake.so)
2. Pacman (arcade_pacman.so)

### Game Descriptions and Rules:
- **Snake**: A classic game where the player controls a snake to eat food and grow without hitting walls or itself.
- **Pacman**: A popular game where the player controls Pacman to navigate a maze, eat pellets, and avoid ghosts. The objective is to clear the maze by eating all the pellets.

## How to Use
1. Make sure you have the required graphic libraries installed on your system.
2. Clone this repository to your local machine.
3. In the root directory of the project, execute the following command to compile the project: `make`
4. To launch the game, run the following command, replacing `arcade_libraryName.so` with the name of the graphic library you want to use:
`./arcade ./lib/arcade_libraryName.so`

## Additional Notes
- Ensure that you follow the guidelines for implementing dynamic libraries and managing game logic as described in the project requirements.
- For more detailed descriptions and rules of the games, please refer to the documentation provided with each game.
Enjoy gaming on Arcade! 🎮 :)

## The Creators :
- jaures.agossou@epitech.eu
- shallum.setondji@epitech.eu
- houcham.mama-gao@epitech.eu