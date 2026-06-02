#ifndef _LCOM_XPMS_H_
#define _LCOM_XPMS_H_

#include <lcom/lcf.h>

/* =====================================================================
 * PLAYER 1 - Fireboy (16x16) - Red/Orange fire character
 * ===================================================================== */
static const char *fireboy_xpm[] = {
    "16 16 5 1",
    "  c None",
    "R c #FF2200",
    "O c #FF8800",
    "Y c #FFCC00",
    ". c #CC1100",
    "     RRRRRRR    ",
    "    ROOOOOOOOR  ",
    "   ROOOOOOOOOOR ",
    "  ROOOYYYYOOOOR ",
    "  ROOYYYYYOOOOR ",
    "  ROOYYYYOOOOOR ",
    "  ROOOOOOOOOOOR ",
    "  ROOOO..OOOOOR ",
    "  ROOOO..OOOOOR ",
    "   ROOOOOOOOOOR ",
    "   RRROOOOORRR  ",
    "      RRRRR     ",
    "     RR   RR    ",
    "     RR   RR    ",
    "    RRRR RRRR   ",
    "                "
};

/* =====================================================================
 * PLAYER 2 - Watergirl (16x16) - Blue water character
 * ===================================================================== */
static const char *watergirl_xpm[] = {
    "16 16 5 1",
    "  c None",
    "B c #0044FF",
    "C c #00AAFF",
    "W c #AADDFF",
    ". c #003399",
    "     BBBBBBB    ",
    "    BCCCCCCCB   ",
    "   BCCCCCCCCCB  ",
    "  BCCCWWWCCCCCB ",
    "  BCCWWWWWCCCB  ",
    "  BCCWWWWCCCCB  ",
    "  BCCCCCCCCCCCB ",
    "  BCCCC..CCCCB  ",
    "  BCCCC..CCCCB  ",
    "   BCCCCCCCCCB  ",
    "   BBBCCCCCBBB  ",
    "      BBBBB     ",
    "     BB   BB    ",
    "     BB   BB    ",
    "    BBBB BBBB   ",
    "                "
};

/* =====================================================================
 * STONE TILE (16x16) - Grey platform tile
 * ===================================================================== */
static const char *stone_tile_xpm[] = {
    "16 16 4 1",
    "  c None",
    "D c #888888",
    "L c #AAAAAA",
    "S c #666666",
    "LLLLLLLLLLLLLLLL",
    "LDDDDDDDDDDDDDDL",
    "LDDDDDDDDDDDDDDL",
    "LDDDDDDDDDDDDDSL",
    "LDDDDDDDDDDDDDSL",
    "LSSSSSSSSSSSSSSL",
    "LDDDDDDDDDDDDDDL",
    "LDDDDDDDDDDDDDDL",
    "LDDDDDDDDDDDDDSL",
    "LDDDDDDDDDDDDDSL",
    "LDDDDDDDDDDDDDSL",
    "LSSSSSSSSSSSSSSL",
    "LDDDDDDDDDDDDDDL",
    "LDDDDDDDDDDDDDDL",
    "LDDDDDDDDDDDDDSL",
    "SSSSSSSSSSSSSSSS"
};

/* =====================================================================
 * LAVA TILE (16x16) - Red/Orange lava tile (hazard for Watergirl)
 * ===================================================================== */
static const char *lava_tile_xpm[] = {
    "16 16 4 1",
    "  c None",
    "R c #FF2200",
    "O c #FF6600",
    "Y c #FFAA00",
    "YYYYYYRRRRYYYYYY",
    "YYYYRRROOORRRYYYY",
    "YYRROOOOOOOORRYY",
    "YROOOOOOOOOOOORY",
    "ROOOOOOOOOOOOOOR",
    "ROOOOOOOOOOOOOOR",
    "ROOORRRRRRROOOOOR",
    "ROORROOOORRROOOOR",
    "ROORROOOORRROOOR",
    "ROOORRRRRRROOOOOR",
    "ROOOOOOOOOOOOOOR",
    "ROOOOOOOOOOOOOOR",
    "YROOOOOOOOOOOORY",
    "YYRROOOOOOOORRYY",
    "YYYYRRROOORRRYYYY",
    "YYYYYYRRRRYYYYYY"
};

/* =====================================================================
 * WATER TILE (16x16) - Blue water tile (hazard for Fireboy)
 * ===================================================================== */
static const char *water_tile_xpm[] = {
    "16 16 4 1",
    "  c None",
    "B c #0033CC",
    "O c #0077FF",
    "W c #55AAFF",
    "WWWWWBBBBWWWWWWW",
    "WWWBBBOOOBBBBWWW",
    "WWBBOOOOOOOBBWWW",
    "WBOOOOOOOOOOOOBW",
    "BOOOOOOOOOOOOOOB",
    "BOOOOOOOOOOOOOOB",
    "BOOOBBBBBBBOOOOB",
    "BOOBBOOOOBBBOOB",
    "BOOBBOOOOBBBOOOB",
    "BOOOBBBBBBBOOOOB",
    "BOOOOOOOOOOOOOOB",
    "BOOOOOOOOOOOOOOB",
    "WBOOOOOOOOOOOOBW",
    "WWBBOOOOOOOBBWWW",
    "WWWBBBOOOBBBBWWW",
    "WWWWWBBBBWWWWWWW"
};

/* =====================================================================
 * ACID TILE (16x16) - Green acid tile (hazard for both)
 * ===================================================================== */
static const char *acid_tile_xpm[] = {
    "16 16 4 1",
    "  c None",
    "G c #009900",
    "A c #00DD00",
    "L c #88FF00",
    "LLLLLGGGGLLLLLL",
    "LLLGGGAAAGGGLL",
    "LLGGAAAAAAAAGG",
    "LGAAAAAAAAAAALG",
    "GAAAAAAAAAAAAG",
    "GAAAAAAAAAAAAG",
    "GAAAGGGGGAAAAG",
    "GAAGAAAAAGAAAG",
    "GAAGAAAAAGAAAG",
    "GAAAGGGGGAAAAG",
    "GAAAAAAAAAAAAG",
    "GAAAAAAAAAAAAG",
    "LGAAAAAAAAAAALG",
    "LLGGAAAAAAAAGG",
    "LLLGGGAAAGGGLL",
    "LLLLLGGGGLLLLLL"
};

/* =====================================================================
 * EXIT DOOR (16x16) - Gold/Yellow exit portal
 * ===================================================================== */
static const char *exit_door_xpm[] = {
    "16 16 4 1",
    "  c None",
    "G c #FFD700",
    "Y c #FFEE88",
    "D c #CC9900",
    "GGGGGGGGGGGGGGGG",
    "GDDDDDDDDDDDDDGG",
    "GDYYYYYYYYYYYYG",
    "GDYYYYYYYYYYYYG",
    "GDYYYYYYYYYYYYG",
    "GDYYYYYYYYYYYYG",
    "GDYYYYYYYYYYYYG",
    "GDYYYYYYYYYYYYG",
    "GDYYYYYYYYYYYYG",
    "GDYYYYYYYYYYYYG",
    "GDYYY    YYYYG",
    "GDYYY    YYYYG",
    "GDYYY    YYYYG",
    "GDYYYYYYYYYYYYG",
    "GDDDDDDDDDDDDDGG",
    "GGGGGGGGGGGGGGGG"
};

/* =====================================================================
 * CURSOR / CROSSHAIR (16x16) - White cursor sprite
 * ===================================================================== */
static const char *cursor_xpm[] = {
    "16 16 3 1",
    "  c None",
    "W c #FFFFFF",
    "B c #000000",
    "       BWB      ",
    "       BWB      ",
    "       BWB      ",
    "       BWB      ",
    "       BWB      ",
    "BBBBBBB W BBBBBB",
    "WWWWWWW   WWWWWW",
    "BBBBBBB W BBBBBB",
    "       BWB      ",
    "       BWB      ",
    "       BWB      ",
    "       BWB      ",
    "       BWB      ",
    "                ",
    "                ",
    "                "
};

#endif // _LCOM_XPMS_H_
