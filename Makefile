# 컴파일러와 플래그 설정
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g

# 실행 파일 이름
NAME = minishell

# 디렉터리 설정
SRC_DIR = .
LIBFT_DIR = ./libft
OBJ_DIR = ./obj

# 소스 파일
SRC = builtin.c \
      builtin_utils.c \
	  builtin_export.c \
      custom_cmd.c \
      get_next_line_utils.c \
      get_next_line.c \
      envp.c \
      error.c \
      exec_cmd.c \
      exec_fork.c \
      expand.c \
      fill_node.c \
      get_here_doc.c \
      get_params.c \
      main.c \
      matrix.c \
      parse_args.c \
      shell.c \
      signal_and_utills.c \
      token_str.c \
      token_str_sc.c \
      trimming.c \
      utills.c

# 객체 파일 리스트
OBJ = $(addprefix $(OBJ_DIR)/, $(notdir $(SRC:.c=.o)))

# 링크할 라이브러리 설정
LIBFT = $(LIBFT_DIR)/libft.a

# vpath 설정
vpath %.c $(SRC_DIR) $(LIBFT_DIR)

# 기본 규칙
all: $(NAME)

# minishell 실행 파일 생성
$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) -o $@ $(OBJ) -L$(LIBFT_DIR) -lft -lreadline -lncurses -no-pie

# libft.a 생성
$(LIBFT):
	@$(MAKE) bonus -C $(LIBFT_DIR)

# 객체 파일 생성 규칙
$(OBJ_DIR)/%.o: %.c minishell.h
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# clean 규칙: 객체 파일 제거
clean:
	rm -rf $(OBJ_DIR)
	@$(MAKE) -C $(LIBFT_DIR) clean

# fclean 규칙: 객체 파일 및 실행 파일 제거
fclean: clean
	rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean

# re 규칙: 다시 빌드
re: fclean all

# phony 타겟 설정
.PHONY: all clean fclean re
