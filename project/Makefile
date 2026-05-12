# name of the program (Minix service)
PROG=proj

# source code files to be compiled
SRCS = src/main.c

# additional compilation flags
CPPFLAGS += -pedantic -I../ -D __LCOM_OPTIMIZED__

# list of library dependencies (for Lab 2, 3, 4, 5)
DPADD += ${LIBLCF} ${LIBTIMER} ${LIBKBD} ${LIBMOUSE} ${LIBVIDEO}

# the corresponding library paths
LDFLAGS += -L../lab2 -L../lab3 -L../lab4 -L../lab5

# the corresponding libraries to link
LDADD += -llcf -ltimer -lkbd -lmouse -lvideo

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
