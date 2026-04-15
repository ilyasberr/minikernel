#ifndef STRING_H
#define STRING_H

// Compare deux chaînes de caractères
int strcmp(const char* s1, const char* s2);

// Calcule la longueur d'une chaîne
int strlen(const char* s);

// Remplit une zone mémoire avec une valeur (utile pour vider des buffers)
void memset(void* dest, int val, int len);

#endif