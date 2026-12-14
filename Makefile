NAME        = webserv
CXX         = c++
CXXFLAGS    = -Wall -Wextra -Werror -std=c++98 -Iinclude
RM          = rm -rf
OBJDIR      = obj

SRCS        = src/main.cpp \
              src/config/RouteConfig.cpp \
              src/config/ServerConfig.cpp \
              src/config/ConfigTokenizer.cpp \
              src/config/ConfigParser.cpp

OBJS        = $(SRCS:src/%.cpp=$(OBJDIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

$(OBJDIR)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJDIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re

