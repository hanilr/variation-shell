/* VARIATION - UI  */
/* MADE BY @hanilr */
// STANDARD LIBRARY
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

// DIY LINKER
#include "base.h"
#include "ui.h"

// SUBMODULE LIBRARY
#define VN_UI_IMPLEMENTATION
#define VN_WIDGET
#include "submodules/variation-ui/vn_ui.h"

int ui_size(int* y, int* x) {
    struct winsize tui;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &tui) == -1) { return 1; }
    if (y) *y = tui.ws_row;
    if (x) *x = tui.ws_col;
    return 0;
}

void ui_cursor(char* fg, char* bg, char* style) {
    VN_UI_TEXT vnt;
    strcpy(vnt.color_fg, fg);
    strcpy(vnt.color_bg, bg);
    strcpy(vnt.text_style, style);
    vn_print(" > ", vnt);
}

void ui_init(char* fg, char* bg, char* style) {
    VN_UI_TEXT vnt;
    strcpy(vnt.color_fg, fg);
    strcpy(vnt.color_bg, bg);
    strcpy(vnt.text_style, style);

    // TERMINAL SIZE
    int x, y;
    if (ui_size(&y, &x) == 1) {
        vn_error(fg, bg, TERMINAL_SIZE);
    } 

    // WIDGET ATTRIBUTES
    VN_UI_WIDGET vnw;
    vnw.height = y;
    vnw.width = x;
    vnw.pos_x = 0;
    vnw.pos_y = 0;
    
    vn_code("screen:clear");
    vn_bg(' ', vnt, vnw);
    vn_gotoxy(0, 0);
}

char* ui_input(void) {
    // COLOR DEFINATIONS
    char* color_fg_white = vn_color("#e9e9e9", 'f');
    char* color_bg_black = vn_color("#161616", 'b');

    char* input = malloc(1024);

    printf("%s%s", color_fg_white, color_bg_black);
    if (fgets(input, 1024, stdin) == NULL) {
        free(input);
        return NULL;
    }
    printf("%s", vn_text_reset);

    return input;
}