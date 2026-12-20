#ifndef MENU_H
#define MENU_H

#define COUNT_OPTIONS	3

void menu_print_hardware();

void menu_print_time();

void menu_if_selected_print(unsigned int n, char *str, unsigned int selected);

void menu_start();

#endif
