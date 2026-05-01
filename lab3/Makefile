# Nome do programa
PROG = lab3 

# O lab3.c é o único ficheiro fonte para o programa principal
SRCS = lab3.c 

CFLAGS += -pedantic
CPPFLAGS += -D LAB3

# Define library properties
LIB_NAME = libkbd.a
LIB_SRCS = kbd.c kbc.c
LIB_OBJS = ${LIB_SRCS:.c=.o}
CLEANFILES += ${LIB_NAME} ${LIB_OBJS}

# Dependências: libkbd.a (local) e libtimer.a (do lab2)
DPADD += ${LIBLCF} ${LIB_NAME}
LDADD += -llcf -L. -lkbd -L../lab2 -ltimer

all: lib

lib: ${LIB_OBJS}
	ar rcs ${LIB_NAME} ${LIB_OBJS}

.include <minix.lcom.mk>