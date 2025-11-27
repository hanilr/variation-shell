/* VARIATION - MAIN */
/* MADE BY @hanilr  */
// STANDARD LIBRARY
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// DIY LIBRARY
#include "src/base.h"
#include "src/ui.h"

// SUBMODULE LIBRARY
#include "src/submodules/variation-ui/vn_ui.h"

#define MAX_ARGS 64 // FOR PARSE

// EXECUTER
void vn_exec(char **args) {
    // COLOR DEFINATIONS
    char* color_fg_white = vn_color("#e9e9e9", 'f');
    char* color_bg_black = vn_color("#161616", 'b');

    pid_t pid = fork();

    if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            vn_error(color_fg_white, color_bg_black, COMMAND);
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        vn_error(color_fg_white, color_bg_black, FORK);
    } else {
        wait(NULL);
    }

    free(color_fg_white);
    free(color_bg_black);
}

int main(int argc, char *argv[]) {
    // COLOR DEFINATIONS
    char* color_fg_white = vn_color("#e9e9e9", 'f');
    char* color_bg_black = vn_color("#161616", 'b');

    // TEXT ATTRIBUTES
    VN_UI_TEXT vnt;
    strcpy(vnt.color_fg, color_fg_white);
    strcpy(vnt.color_bg, color_bg_black);
    strcpy(vnt.text_style, "");

    // WORKFLOW
    VN_BOOL workflow = TRUE;
    if (workflow == TRUE) { // Working loop
        ui_init(vnt.color_fg, vnt.color_bg, vnt.text_style);
        while (workflow == TRUE) {
            ui_cursor(vnt.color_fg, vnt.color_bg, vnt.text_style);
            char *input = ui_input();

            if (input == NULL || strlen(input) == 0) {
                if(input) free(input);
                continue;
            } // IF INPUT EMPTY

            // PARSE
            char *args[MAX_ARGS];
            int i = 0;
            char *token = strtok(input, " \t\r\n");
            
            while (token != NULL && i < MAX_ARGS - 1) {
                args[i++] = token;
                token = strtok(NULL, " \t\r\n");
            }

            args[i] = NULL;
            if (args[0] == NULL) {
                free(input);
                continue;
            }

            // COMMANDS
            if (!strcmp(input, "exit")) { // EXIT FROM SHELL
                workflow = FALSE;
            } else if (!strcmp(input, "version")) { // VERSION OF SHELL
                vn_print("\n[Variation](1.0.0)\n", vnt);
            } else if (strcmp(args[0], "cd") == 0) {
                if (args[1] == NULL) {
                    vn_error(color_fg_white, color_bg_black, ARGUMENT);
                } else {
                    if (chdir(args[1]) != 0) {
                        vn_error(color_fg_white, color_bg_black, DIRECTORY);
                    }
                }
            } else { // OTHER
                vn_exec(args);
            } 
            vn_print("\n", vnt);
            free(input);
        }
    } else { // Error for loop
        vn_error(color_fg_white, color_bg_black, LOOP);
        return 1;
    }

    // WORKFLOW CHECKING
    if (workflow == TRUE) { // Exit from loop but not with success
        vn_error(color_fg_white, color_bg_black, UNEXPECTED_LOOP_EXIT);
        return 1;
    }

    return 0;
}