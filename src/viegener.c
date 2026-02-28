#include <stdio.h>
#include <string.h>
#include "viegener.h"

static const char *alphabet = " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~";
#define ALPHABET_SIZE  95
#define lower_bound 31
#define upper_bound 127

static int alph_index(char symb)
{
    const char *ptr = strchr(alphabet, symb);
    return ptr ? (int)(ptr - alphabet) : -1;
}

static void encrypt(char *text, char *key, size_t len_text)
{
    
    size_t string_size = len_text;
    size_t key_size = strlen(key);
    for(size_t i = 0;i<string_size;i++)
    {  
        if(text[i]>lower_bound && text[i]<upper_bound)
            text[i] = alphabet[(alph_index(text[i])+alph_index(key[i%key_size]))%ALPHABET_SIZE];
    }
}

static void decrypt(char *text, char *key, size_t len_text)
{
    size_t string_size = len_text;
    size_t key_size = strlen(key);
    for(size_t i = 0;i<string_size;i++)
    {  if(text[i]>lower_bound && text[i]<upper_bound)
            text[i] = alphabet[((alph_index(text[i])-alph_index(key[i%key_size]))%ALPHABET_SIZE+ALPHABET_SIZE)%ALPHABET_SIZE];
    }
}


ViegCipher viegener = {
    .alph_index = alph_index,
    .encrypt = encrypt,
    .decrypt = decrypt
};

