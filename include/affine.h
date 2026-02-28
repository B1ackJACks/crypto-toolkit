#ifndef AFFINE_H
#define AFFINE_H


typedef struct {
int (*gcd_ext)(int x, int m);
int (*alph_index)(char symb);
void (*encrypt)(char *text, int k_1, int k_2, size_t len_text);
void (*decrypt)(char *text, int k_1, int k_2, size_t len_text);
} AffineCipher;

extern AffineCipher affine;

#endif
