#include "/home/franek/VSS/drivers/cpu/cpu.h"
#include "/home/franek/VSS/drivers/vga/vga.h"
#include "/home/franek/VSS/drivers/keyboard/keyboard.h"
#include "/home/franek/VSS/drivers/std/othstd.h"

#include "/home/franek/VSS/programs/shell/shell.h"

void kernel_main(void)
{	
	shell_start();
}
