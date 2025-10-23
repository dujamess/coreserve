NAME := webserv

CPP := c++

CPPFLAGS := -Wall -Wextra -Werror -std=c++98

SRCS := src/main.cpp \
		src/server/Server.cpp \
		src/client/Client.cpp \
		src/client/HttpRequest.cpp \
		src/client/HttpResponse.cpp \
		src/config/Config.cpp \
		src/config/Data_server.cpp \
		src/config/pars_config.cpp \
		src/methods/HttpMethod.cpp \
		src/methods/GetMethod.cpp \
		src/methods/PostMethod.cpp \
		src/methods/DeleteMethod.cpp \
		src/methods/permission.cpp \
		src/methods/Content_Type.cpp \
		src/CGI/CGI.cpp

OBJS := ${SRCS:.cpp=.o}

RM := rm -f

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJS)
	$(CPP) $(CPPFLAGS) $^ -o ${NAME}

.cpp.o:
	$(CPP) $(CPPFLAGS) -c $< -o $@

clean:
	${RM} ${OBJS}

fclean: clean
	${RM} ${NAME}

re: fclean all

