# Nome do programa
PROG = lab4 

# Dizer ao compilador onde ir buscar o código dos labs anteriores
.PATH: ${.CURDIR}/../lab2
.PATH: ${.CURDIR}/../lab3

# Todos os ficheiros C que vamos precisar
SRCS = lab4.c mouse.c kbc.c timer.c utils.c

# Flags
CFLAGS += -pedantic

# Apenas a LCF, limpo e direto
DPADD += ${LIBLCF}
LDADD += -llcf

.include <minix.lcom.mk>