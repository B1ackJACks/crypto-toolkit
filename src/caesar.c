#include <stdio.h>
#include <string.h>
#include "caesar.h"



static const char *alphabet = " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~";
#define ALPHABET_SIZE  96
#define lower_bound 31
#define upper_bound 127

static int alph_index(char symb)
{
    const char *ptr = strchr(alphabet, symb);
    return ptr ? (int)(ptr - alphabet) : -1;
}



static void encrypt(char *text, int key,size_t len_text)
{   
    key = key%ALPHABET_SIZE;
    size_t string_size = len_text;
     for(int i = 0;i<string_size;i++)
   {
    if (text[i]>lower_bound && text[i]<upper_bound)
        text[i] = alphabet[(alph_index(text[i])+key)%ALPHABET_SIZE];
   }
}

static void decrypt(char *text, int key,size_t len_text)
{   
    key = key%ALPHABET_SIZE;
    size_t string_size = len_text;
     for(int i = 0;i<string_size;i++)
   {
     if(text[i]>lower_bound && text[i]<upper_bound)
        text[i] = alphabet[(alph_index(text[i])-key+ALPHABET_SIZE)%ALPHABET_SIZE];
   }
}


CaesarCipher caesar = {
	.alph_index = alph_index,
	.encrypt = encrypt,
	.decrypt = decrypt
};

