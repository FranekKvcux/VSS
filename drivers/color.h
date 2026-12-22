#ifndef COLOR_H
#define COLOR_H

#include "/home/franek/VSS/drivers/vga/vga.h"

#define BG				BLACK
#define INV_BG			WHITE

#define BASIC  			MAKE_COLOR(INV_BG, BG)
#define ERROR  			MAKE_COLOR(RED, BG)
#define PROMPT 			MAKE_COLOR(LIGHT_MAGENTA, BG)
#define INV_BASIC		MAKE_COLOR(BG, INV_BG)
#define INFO			MAKE_COLOR(LIGHT_GREEN, BG)

#endif
