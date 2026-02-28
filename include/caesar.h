#ifndef CAESAR_H
#define CAESAR_H

typedef struct {
int (*alph_index)(char symb);
void (*encrypt)(char *text, int key, size_t len_text);
void (*decrypt)(char *text, int key, size_t len_text);
} CaesarCipher;

extern CaesarCipher caesar;
#endif
