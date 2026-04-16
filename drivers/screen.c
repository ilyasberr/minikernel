#include "screen.h"

#define VGA_ADDRESS 0xB8000
#define MAX_COLS 80
#define MAX_ROWS 25
#define WHITE_ON_BLACK 0x0F

static int cursor_row = 0;
static int cursor_col = 0;

// Fonction interne pour afficher un seul caractère
static void put_char(char c) {
    unsigned char* vga = (unsigned char*) VGA_ADDRESS;
    
    if (c == '\n') {
        cursor_col = 0;
        cursor_row++;
    } else {
        int index = (cursor_row * MAX_COLS + cursor_col) * 2;
        vga[index] = c;
        vga[index + 1] = WHITE_ON_BLACK;
        cursor_col++;
    }

    // Si on arrive au bout de la ligne
    if (cursor_col >= MAX_COLS) {
        cursor_col = 0;
        cursor_row++;
    }
}

// Affiche une chaîne de caractères
void kprint(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        put_char(str[i]);
    }
}

// Fait un saut de ligne
void kprint_newline() {
    put_char('\n');
}

// Efface l'écran
void clear_screen() {
    unsigned char* vga = (unsigned char*) VGA_ADDRESS;
    for (int i = 0; i < MAX_COLS * MAX_ROWS * 2; i += 2) {
        vga[i] = ' ';
        vga[i + 1] = WHITE_ON_BLACK;
    }
    cursor_row = 0;
    cursor_col = 0;
}

void erase_char() {
    if (cursor_col > 0) {
        cursor_col--;
    } else if (cursor_row > 0) {
        cursor_row--;
        cursor_col = MAX_COLS - 1;
    }
    unsigned char* vga = (unsigned char*) VGA_ADDRESS;
    int index = (cursor_row * MAX_COLS + cursor_col) * 2;
    vga[index]     = ' ';
    vga[index + 1] = WHITE_ON_BLACK;
}