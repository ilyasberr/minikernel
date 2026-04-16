#include "keyboard.h"

// Fonction pour lire un octet sur un port matériel (Assembleur inline)
static unsigned char port_in(unsigned short port) {
    unsigned char result;
    __asm__("in %%dx, %%al" : "=a"(result) : "d"(port));
    return result;
}

static char scancode_to_ascii[] = {
    0,   0,  '1','2','3','4','5','6','7','8','9','0','-','=',
    '\b','\t','a','z','e','r','t','y','u','i','o','p','[',']',
    '\n', 0, 'q','s','d','f','g','h','j','k','l','m','\'' ,'`',
    0,  '\\','w','x','c','v','b','n',',',';',':','!', 0,  0,
    0,  ' '
};

char read_char() {
    unsigned char scancode;
    unsigned char last = 0;

    while (1) {
        // Attendre que le buffer clavier soit prêt
        while (!(port_in(0x64) & 0x01));
        
        scancode = port_in(0x60);

        // Ignorer les key-release (bit 7 = 1)
        if (scancode & 0x80) {
            last = 0;
            continue;
        }

        // Ignorer les scancodes étendus (flèches etc.)
        if (scancode == 0xE0) continue;

        // Ignorer si c'est le même scancode que la dernière fois
        if (scancode == last) continue;

        last = scancode;

        if (scancode < sizeof(scancode_to_ascii))
            return scancode_to_ascii[scancode];
    }
}