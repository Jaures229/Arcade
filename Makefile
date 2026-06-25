##
## EPITECH PROJECT, 2024
## B-OOP-400-COT-4-1-arcade-jaures.agossou
## File description:
## Makefile
##

SRC 	=	main.cpp	\
		Core.cpp	\

NAME	=	arcade

all: $(NAME)

$(NAME):
	g++ $(SRC) -o $(NAME) -g3 -ldl
	make -C Game -s
	make -C Graphical -s

core:
	g++ $(SRC) -o $(NAME) -g3 -ldl

games:
	make -C Game -s

graphicals:
	make -C Graphical -s

clean:
	rm -f *#
	rm -f *~
	rm -f *.o
	rm -f Graphical/*.o
	rm -f Game/*.o
	rm -f Game/snake/*.o
	rm -f lib/*

fclean: clean
	rm -f $(NAME)

re:	fclean all
