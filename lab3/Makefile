# Nome do programa
PROG = lab3 

# Vamos buscar os ficheiros diretamente em vez de usar as bibliotecas .a
# Isto OBRIGA o compilador a usar o teu código e esmaga as funções da LCF
SRCS = lab3.c kbc.c kbd.c ../lab2/timer.c ../lab2/utils.c

CFLAGS += -pedantic
CPPFLAGS += -D LAB3

# Apenas a LCF aqui, limpo e simples
DPADD += ${LIBLCF}
LDADD += -llcf

.include <minix.lcom.mk>