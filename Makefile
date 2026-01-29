NAME = microshell
CC = cc
C_FLAGS = -Wall -Wextra -Werror
SRC_FILES = ./main.c
OBJ_FILES = ${SRC_FILES:.c=.o}

all : ${NAME}

${NAME} : ${OBJ_FILES}
	${CC} ${C_FLAGS} -o ${NAME} ${OBJ_FILES}

%.o : %.c
	${CC} ${C_FLAGS} -c $< -o $@

clean :
	rm -rf ${OBJ_FILES}

fclean : clean
	rm -f ${NAME}

re : fclean all
