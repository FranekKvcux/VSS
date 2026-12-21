#ifndef COLOR_H
#define COLOR_H

#include "/home/franek/VSS/drivers/vga/vga.h"

#define BG				BLACK
#define INV_BG			WHITE

#define BASIC  			MAKE_COLOR(WHITE, BG)
#define ERROR  			MAKE_COLOR(RED, BG)
#define PROMPT 			MAKE_COLOR(YELLOW, BG)
#define INV_BASIC		MAKE_COLOR(BLUE, INV_BG)
#define INFO			MAKE_COLOR(LIGHT_GREEN, BG)

#endif
