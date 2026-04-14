# Nome do executável
PROG = lab4

# Ficheiros de código exclusivos do Lab 4
SRCS = lab4.c mouse.c

# Flags de Compilação
# -I../lab2 e -I../lab3 permitem que faças #include "i8042.h" ou "kbc.h" 
CFLAGS += -pedantic -I../lab2 -I../lab3

# 1. Linkagem à biblioteca do Timer (Lab 2)
DPADD += ../lab2/libtimer.a
LDADD += -L../lab2 -ltimer

# 2. Linkagem à biblioteca do KBC/Teclado (Lab 3)
DPADD += ../lab3/libkbc.a
LDADD += -L../lab3 -lkbc

# 3. LCF
DPADD += ${LIBLCF}
LDADD += -llcf

.include <minix.lcom.mk>