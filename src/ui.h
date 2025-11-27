/* VARIATION - UI */
#ifndef _UI_H
#define _UI_H

// GET UI SIZE
int ui_size(int* y, int* x);

// PRINT CURSOR
void ui_cursor(char* fg, char* bg, char* style);

// INITIAL UI
void ui_init(char* fg, char* bg, char* style);

// GET INPUT IN UI
char* ui_input(void);

#endif // MADE BY @hanilr