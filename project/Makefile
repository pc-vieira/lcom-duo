# name of the program (Minix service)
PROG=proj

# Add directories to search for source files
.PATH.c: src src/game

# source code files to be compiled
SRCS = main.c video_gr.c controls.c physics.c state.c text_renderer.c map_loader.c rtc.c leaderboard.c

# additional compilation flags
CPPFLAGS += -pedantic -I../ -D __LCOM_OPTIMIZED__

# list of library dependencies (for Lab 2, 3, 4, 5)
DPADD += ${LIBLCF} ${LIBTIMER} ${LIBKBD} ${LIBMOUSE} ${LIBVIDEO}

# the corresponding library paths
LDFLAGS += -L../lab2 -L../lab3 -L../lab4 -L../lab5

# the corresponding libraries to link
LDADD += -lvideo -lmouse -lkbd -ltimer -llcf

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
