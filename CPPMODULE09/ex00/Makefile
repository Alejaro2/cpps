NAME = btc

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

SRCS = main.cpp BitcoinExchange.cpp
OBJ_DIR = obj
OBJS = $(SRCS:%.cpp=$(OBJ_DIR)/%.o)

GREEN = \033[38;2;0;200;100m
BLUE = \033[38;2;100;150;250m
RED = \033[38;2;200;100;100m
RESET = \033[0m

all: $(NAME)

$(NAME): $(OBJS)
	@$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)✔ $(NAME) compiled!$(RESET)"

$(OBJ_DIR)/%.o: %.cpp BitcoinExchange.hpp
	@mkdir -p $(OBJ_DIR)
	@$(CXX) $(CXXFLAGS) -c $< -o $@
	@echo "$(BLUE)  Compiling $<$(RESET)"

clean:
	@rm -rf $(OBJ_DIR)
	@echo "$(RED)✖ Objects cleaned!$(RESET)"

fclean: clean
	@rm -f $(NAME)
	@echo "$(RED)✖ $(NAME) removed!$(RESET)"

re: fclean all

.PHONY: all clean fclean re