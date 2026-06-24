# E89 Pedagogical & Technical Lab
# project: chat
# created on:  2026-04-04 - 14:47 +0100
# 1st author:  armand.bassin
# description: makefile

NAME = chat_server

SRCS = src/multi_echo.c \
	   src/get_opt.c \
	   src/fallback.c \
	   src/decision_table.c \
	   src/nick.c \
	   src/wisp.c \
	   src/kick.c \
	   src/logout.c \
	   src/mute.c \
	   src/juan.c \
	   src/ouch.c \
	   src/horror.c \
	   src/macron.c \
	   src/gnomed.c \
	   src/man.c \
	   src/rickroll.c \
	   src/spungboy.c \
	   src/send_file.c

MAIN = src/main.c

TEST= test/get_opt.c \
	  test/fallback.c \
	  test/accept_full.c \
	  test/helper_socket.c \
	  test/kick.c \
	  test/wisp.c

CFLAGS = -Wall -Wextra -Werror -Iinclude -I../libstu/include

OBJS = $(SRCS:.c=.o)
MAIN_OBJ = $(MAIN:.c=.o)
OBJT = $(TEST:.c=.o)

all: $(NAME) ut.out

$(NAME): $(OBJS) $(MAIN_OBJ) libstu.a
	gcc $(CFLAGS) $(OBJS) $(MAIN_OBJ) libstu.a -o $(NAME)

ut.out: $(OBJS) $(OBJT) libstu.a
	gcc $(CFLAGS) $(OBJS) $(OBJT) libstu.a -lcriterion -o ut.out

clean:
	rm -f $(OBJS) $(MAIN_OBJ) $(OBJT)
	rm -f libstu.a

fclean: clean
	rm -f $(NAME) ut.out
	$(MAKE) -C ../libstu fclean

re:
	$(MAKE) fclean
	$(MAKE) all

libstu.a:
	$(MAKE) -C ../libstu libstu.a
	cp ../libstu/libstu.a .

.PHONY: all clean fclean re
