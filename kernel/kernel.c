#include "../include/screen.h"
#include "../include/keyboard.h"
#include "../include/string.h"

#define VERSION "1.0"

void execute_command(char* input) {
    if (strcmp(input, "help") == 0) {
        kprint("Commandes: help, clear, version, echo\n"); [cite: 42]
    } else if (strcmp(input, "clear") == 0) {
        clear_screen(); [cite: 44]
    } else if (strcmp(input, "version") == 0) {
        kprint("MiniKernel Version: "); kprint(VERSION); kprint("\n"); [cite: 46]
    } else if (input[0] == 'e' && input[1] == 'c' && input[2] == 'h' && input[3] == 'o') {
        kprint(input + 5); kprint("\n"); [cite: 48]
    } else if (strlen(input) > 0) {
        kprint("Commande inconnue: "); kprint(input); kprint("\n");
    }
}

void kernel_main() {
    clear_screen();
    kprint("Welcome to MiniKernel\n"); [cite: 29]
    
    char buffer[256];
    int i = 0;

    while(1) { [cite: 49]
        kprint("> ");
    }
}