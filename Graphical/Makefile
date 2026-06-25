##
## EPITECH PROJECT, 2024
## Makefile
## File description:
## Makefile for graphic librairie
##

SRC_NCURSES	=	ncurses.cpp	\
				AGraphic.cpp

SRC_SDL	=	sdl.cpp	\
			AGraphic.cpp

SRC_SFML	=	sfml.cpp	\
				AGraphic.cpp

NCURSES_FILES	=	$(SRC_NCURSES:.cpp=.o)

SDL_FILES	=	$(SRC_SDL:.cpp=.o)

SFML_FILES	=	$(SRC_SFML:.cpp=.o)

LIB_NCURSES	=	arcade_ncurses.so

LIB_SDL	=	arcade_sdl2.so

LIB_SFML	=	arcade_sfml.so

all:	$(LIB_NCURSES)	$(LIB_SDL)	$(LIB_SFML)


$(LIB_NCURSES): $(NCURSES_FILES)
	g++ -shared -o $(LIB_NCURSES) $(SRC_NCURSES) -lncurses  -g -fPIC
	mv $(LIB_NCURSES) ../lib
$(LIB_SDL): $(SDL_FILES)
	g++ -shared -o $(LIB_SDL) $(SRC_SDL) -lSDL2 -lSDL2_image -Wextra -Werror -g -fPIC
	mv $(LIB_SDL) ../lib
$(LIB_SFML): $(SFML_FILES)
	g++ -shared -o $(LIB_SFML) $(SRC_SFML) -Wextra -Werror -g -fPIC
	mv $(LIB_SFML) ../lib

clean:
	rm -f *.o
	rm -f *~
fclean: clean
	rm -f $(LIB_NCURSES)
	rm -f $(LIB_SDL)
	rm -f $(LIB_SFML)

re: clean fclean all
