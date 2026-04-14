# Nome do programa
PROG=   lab3

# Ficheiros que compõem o executável final (o main)
SRCS=   lab3.c

# --- Configuração da Biblioteca ---
LIB_NAME = libkbc.a
LIB_SRCS = kbc.c kbd.c utils.c
LIB_OBJS = ${LIB_SRCS:.c=.o}

# Adicionar ficheiros temporários à limpeza
CLEANFILES += ${LIB_NAME} ${LIB_OBJS}

# Flags de compilação
CPPFLAGS += -pedantic -D LAB3
CFLAGS += -I../lab2

# 1. Linkar com a Biblioteca do Timer (Lab 2)
DPADD += ../lab2/libtimer.a
LDADD += -L../lab2 -ltimer

# 2. Linkar com a nova Biblioteca do KBC (Próprio Lab 3)
DPADD += ${LIB_NAME}
LDADD += -L. -lkbc

# 3. Linkar com a LCF
DPADD += ${LIBLCF}
LDADD += -llcf

# Alvo principal: construir a biblioteca antes do executável
all: lib

lib: ${LIB_OBJS}
	ar rcs ${LIB_NAME} ${LIB_OBJS}

# Incluir regras de compilação de LCOM
.include <minix.lcom.mk>