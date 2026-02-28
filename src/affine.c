#include <string.h>
#include <stdio.h>
#include "affine.h"

// Printable ASCII alphabet (95 chars, codes 32-126)
static const char *alphabet = " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~";
#define ALPHABET_SIZE  95
#define lower_bound 31
#define upper_bound 127

// Validate and normalize key k1 (must be coprime to 95 for inverse to exist)
int validate_keys(int k1, int k2) {
    k1 = (k1 % ALPHABET_SIZE + ALPHABET_SIZE) % ALPHABET_SIZE;
    
}

// Extended Euclidean Algorithm to find modular multiplicative inverse
int gcd_ext(int x, int m)
{
    int old_x = 0;
    int tmp;
    int old_r = m;
    int r = x;
    int q = 0;
    x = 1;

    while(r!=0)
    {   
        q = old_r/r;
        tmp = x;
        x = old_x-q*x;
        old_x = tmp;

        tmp = r;
        r = old_r%r;
        old_r = tmp;
        
    }

    return (old_x%m+m)%m;
}


// Get character index in alphabet, returns -1 if not found
static int alph_index(char symb)
{
    const char *ptr = strchr(alphabet, symb);
    return ptr ? (int)(ptr - alphabet) : -1;
}

// Encrypt using Affine cipher: E(x) = (k1 * x + k2) mod 95
static void encrypt(char *text, int k_1, int k_2,size_t len_text)
{
    k_1 = k_1%ALPHABET_SIZE;
    k_2 = k_2%ALPHABET_SIZE;
    
    size_t string_size = len_text;
    
    for(size_t i = 0;i<string_size;i++)
    {   
        if(text[i]>lower_bound && text[i]<upper_bound)
            text[i] = alphabet[(alph_index(text[i])*k_1+k_2)%ALPHABET_SIZE];
    }
}


// Decrypt using Affine cipher: D(x) = k1^-1 * (x - k2) mod 95
static void decrypt(char *text, int k_1, int k_2,size_t len_text)
{
    k_1 = k_1%ALPHABET_SIZE;
    k_2 = k_2%ALPHABET_SIZE;
    
    size_t string_size = len_text;
    for(size_t i = 0;i<string_size;i++)
    {if(text[i]>lower_bound && text[i]<upper_bound)
        text[i] = alphabet[((alph_index(text[i])-k_2+ALPHABET_SIZE)%ALPHABET_SIZE*gcd_ext(k_1,ALPHABET_SIZE))%ALPHABET_SIZE];
    }
}



// Export cipher interface for use in main.c
AffineCipher affine = {
    .gcd_ext=gcd_ext,
    .alph_index=alph_index,
    .encrypt=encrypt,
    .decrypt=decrypt
};

