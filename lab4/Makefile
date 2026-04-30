# Nome do programa
PROG = lab4 

# O lab4.c é o único ficheiro fonte para o programa principal
SRCS = lab4.c 

CFLAGS += -pedantic

# Define library properties
LIB_NAME = libmouse.a
LIB_SRCS = mouse.c
LIB_OBJS = ${LIB_SRCS:.c=.o}
CLEANFILES += ${LIB_NAME} ${LIB_OBJS}

# Dependências: libmouse.a (local), libkbd.a (do lab3) e libtimer.a (do lab2)
DPADD += ${LIBLCF} ${LIB_NAME}
LDADD += -llcf -L. -lmouse -L../lab3 -lkbd -L../lab2 -ltimer

all: lib

lib: ${LIB_OBJS}
	ar rcs ${LIB_NAME} ${LIB_OBJS}

.include <minix.lcom.mk>