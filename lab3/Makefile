# name of the program (Minix service)
PROG=lab3 

# source code files to be compiled
SRCS=	lab3.c utils.c kbc.c kbd.c timer.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
# (Added -DLAB3 because the lab guide requires it for the counter)
CPPFLAGS += -pedantic -DLAB3
CFLAGS += -Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter

# list of library dependencies 
DPADD += ${LIBLCF} 
LDADD += -llcf

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>