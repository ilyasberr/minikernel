#include "../include/screen.h"

// L'adresse de l'écran VGA
#define VGA_ADDRESS 0xB8000
#define VGA_COLS    80
#define VGA_ROWS    25
#define WHITE_ON_BLACK 0x0F

// On garde en mémoire où est le curseur
static int cursor_row = 0;
static int cursor_col = 0;
static void put_char(char c) {
    // On crée un pointeur vers la mémoire VGA
    unsigned char* vga = (unsigned char*) VGA_ADDRESS;
    // Cas spécial : le retour à la ligne
    if (c == '\n') {
        cursor_col = 0;       // retour au début
        cursor_row++;         // ligne suivante
        return;
    }
    // Calculer où écrire en mémoire
    int index = (cursor_row * VGA_COLS + cursor_col) * 2;
    
    // Écrire le caractère et sa couleur
    vga[index]     = c;              // le caractère
    vga[index + 1] = WHITE_ON_BLACK; // la couleur
    
    // Avancer le curseur
    cursor_col++;
    if (cursor_col >= VGA_COLS) {    // fin de ligne ?
        cursor_col = 0;
        cursor_row++;
    }
}
// Afficher une chaîne de caractères
void kprint(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        put_char(str[i]);
    }
}
// Afficher une chaîne de caractères
void kprint(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        put_char(str[i]);
    }
}
// Effacer tout l'écran
void clear_screen() {
    unsigned char* vga = (unsigned char*) VGA_ADDRESS;
    for (int i = 0; i < VGA_COLS * VGA_ROWS * 2; i += 2) {
        vga[i]     = ' ';            // espace = caractère vide
        vga[i + 1] = WHITE_ON_BLACK;
    }
    cursor_row = 0;
    cursor_col = 0;
}