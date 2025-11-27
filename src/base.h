/* VARIATION - BASE */
#ifndef _BASE_H
#define _BASE_H

// BOOLEAN DEFINATION
typedef enum {
    TRUE = 0,
    FALSE = 1,
} VN_BOOL;

// ERROR DEFINATION
typedef struct {
    const char *name;
    const char *context;
} VN_ERROR;

// ERROR DEFINATIONS
static VN_ERROR LOOP = {"[VN_ERROR]", "Main loop error."};
static VN_ERROR UNEXPECTED_LOOP_EXIT = {"[VN_ERROR]", "Unexpected exit loop error."};

static VN_ERROR TERMINAL_SIZE = {"[VN_ERROR]", "Terminal size obtain error."};

static VN_ERROR COMMAND = {"[VN_ERROR]", "Command not found."};
static VN_ERROR FORK = {"[VN_ERROR]", "Fork error."};

static VN_ERROR ARGUMENT = {"[VN_ERROR]", "Argument not found."};
static VN_ERROR DIRECTORY = {"[VN_ERROR]", "Directory not found."};

// ERROR PRINTING
#define vn_error(fg, bg, error) printf("%s%s%s %s%s\n", fg, bg, error.name, error.context, vn_text_reset)

#endif // MADE BY @hanilr