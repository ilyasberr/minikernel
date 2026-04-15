#include "keyboard.h"

// Fonction pour lire un octet sur un port matériel (Assembleur inline)
static unsigned char port_in(unsigned short port) {
    unsigned char result;
    __asm__("in %%dx, %%al" : "=a"(result) : "d"(port));
    return result;
}

// Table de conversion Scancode -> ASCII (AZERTY/QWERTY simplifié)
static char scancode_to_ascii[] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t', 'q','w','e','r','t','y','u','i','o','p','[',']', '\n',
    0, 'a','s','d','f','g','h','j','k','l',';','\'','`', 0, '\\',
    'z','x','c','v','b','n','m',',','.','/', 0, '*', 0, ' '
};

char read_char() {
    unsigned char scancode;
    // On attend qu'une touche soit pressée (bit de statut)
    scancode = port_in(0x60);
    
    // Si le scancode est valide (inférieur à la taille de notre table)
    if (scancode < 58) {
        return scancode_to_ascii[scancode];
    }
    return 0;
}