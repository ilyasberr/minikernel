#include "../include/screen.h"
#include "../include/keyboard.h"
#include "../include/string.h"

#define VERSION "MiniKernel v1.0"
#define CMD_SIZE 256
// Lire une ligne au clavier
void read_line(char* buf, int max) {
    int i = 0;
    char c;
    while (i < max - 1) {
        c = read_char();
        if (c == 0) continue;

        if (c == '\n') {
            buf[i] = '\0';
            kprint_newline();
            return;
        }

        if (c == '\b' && i > 0) {
            i--;
            erase_char();
            continue;
        }

        if (c == '\b' && i == 0) continue;

        buf[i++] = c;
        char tmp[2] = {c, '\0'};
        kprint(tmp);
    }
    buf[i] = '\0';
    kprint_newline();
}
// Comparer deux chaînes
int streq(const char* a, const char* b) {
    while (*a && *b && *a == *b) { a++; b++; }
    return *a == *b;
}
// Exécuter une commande
void execute(const char* cmd) {
    if (streq(cmd, "help")) {
        kprint("Commandes disponibles :"); kprint_newline();
        kprint("  help    - affiche cette aide"); kprint_newline();
        kprint("  clear   - efface l'ecran"); kprint_newline();
        kprint("  version - version du kernel"); kprint_newline();
        kprint("  echo    - affiche un texte"); kprint_newline();
        kprint("  exit    - eteint le systeme"); kprint_newline();
    } else if (streq(cmd, "clear")) {
        clear_screen();
    } else if (streq(cmd, "version")) {
        kprint(VERSION); kprint_newline();
    } else if (streq(cmd, "exit")) {
        kprint("Arret du systeme..."); kprint_newline();
        __asm__("hlt");
    } else if (cmd[0]=='e' && cmd[1]=='c' && cmd[2]=='h' && cmd[3]=='o' && cmd[4]==' ') {
        kprint(cmd + 5); kprint_newline();
    } else if (cmd[0] != '\0') {
        kprint("Commande inconnue : "); kprint(cmd); kprint_newline();
    }
}
void kernel_main() {
    clear_screen();
    kprint("   Welcome to MiniKernel     "); kprint_newline();
    kprint("=============================="); kprint_newline();
    kprint("Tapez 'help' pour commencer."); kprint_newline();
    kprint_newline();
    char cmd[CMD_SIZE];
    while (1) {
        kprint("> ");
        read_line(cmd, CMD_SIZE);
        execute(cmd);
    }
}