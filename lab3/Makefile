# Nome do programa
PROG=	lab3

# Ficheiros de código fonte
SRCS=	lab3.c utils.c kbc.c kbd.c

# Flags de compilação
CPPFLAGS += -pedantic -D LAB3
CFLAGS += -I../lab2

# Instruções de Linkagem (Ligar à biblioteca do Lab 2)
DPADD += ${LIBLCF} ../lab2/libtimer.a
LDADD += -llcf -L../lab2 -ltimer

# Incluir regras de compilação da LCOM
.include <minix.lcom.mk>