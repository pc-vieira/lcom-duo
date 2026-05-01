# Nome do programa
PROG = lab5

# O lab5.c é o único ficheiro fonte principal
SRCS = lab5.c

# Flags de compilação
CFLAGS += -pedantic
CPPFLAGS += -D LAB5

# Construção da biblioteca libvideo.a
LIB_NAME = libvideo.a
LIB_SRCS = video.c
LIB_OBJS = ${LIB_SRCS:.c=.o}
CLEANFILES += ${LIB_NAME} ${LIB_OBJS}

# Dependências
DPADD += ${LIBLCF} ${LIB_NAME}
LDADD += -llcf -L. -lvideo -L../lab3 -lkbd -L../lab2 -ltimer

all: lib

lib: ${LIB_OBJS}
	ar rcs ${LIB_NAME} ${LIB_OBJS}

# Regra padrão
.include <minix.lcom.mk>
