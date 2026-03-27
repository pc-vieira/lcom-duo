# name of the program (Minix service)
PROG=lab2 

# source code files to be compiled (only lab2.c now, the rest goes to the library)
SRCS = lab2.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic

# Define library properties
LIB_NAME = libtimer.a
LIB_SRCS = timer.c utils.c
LIB_OBJS = ${LIB_SRCS:.c=.o}
CLEANFILES += ${LIB_NAME} ${LIB_OBJS}

# list of library dependencies (added our new library and linker flags)
DPADD += ${LIBLCF} ${LIB_NAME}
LDADD += -llcf -L. -ltimer

# Instruct make to run the lib compilation target before building the lab2 program
all: lib

# Define the lib compilation target
lib: ${LIB_OBJS}
	ar rcs ${LIB_NAME} ${LIB_OBJS}

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>