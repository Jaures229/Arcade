##
## EPITECH PROJECT, 2024
## Makefile
## File description:
## Makefile for game
##

SRC_SNAKE	=	snake.cpp	\

SRC_MENU	=	menu.cpp	\

SRC_PACMAN	=	pacman.cpp	\

SNAKE_FILES	=	$(SRC_SNAKE:.cpp=.o)

MENU_FILES	=	$(SRC_MENU:.cpp=.o)

PACMAN_FILES	=	$(SRC_PACMAN:.cpp=.o)

LIB_PACMAN	=	arcade_pacman.so

LIB_MENU	=	arcade_menu.so

LIB_SNAKE	=	arcade_snake.so


all:	$(SNAKE_FILES) $(PACMAN_FILES) $(MENU_FILES)
	g++ -shared -o $(LIB_SNAKE) $(SRC_SNAKE) -Wextra -Werror -g -fPIC
	mv $(LIB_SNAKE) ../lib
	g++ -shared -o $(LIB_PACMAN) $(SRC_PACMAN) -Wextra -Werror -g -fPIC
	mv $(LIB_PACMAN) ../lib
	g++ -shared -o $(LIB_MENU) $(SRC_MENU)  -Wextra -Werror -g -fPIC
	mv $(LIB_MENU) ../lib

clean:
	rm -f *.o
	rm -f *~
fclean: clean
	rm -f $(LIB_SNAKE)
	rm -f $(LIB_PACMAN)

re: clean fclean all
