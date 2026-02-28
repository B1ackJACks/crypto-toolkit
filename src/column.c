#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "column.h"

// Validate key: must contain digits 1 to key_length, no duplicates
int check_key_format(char *key)
{
    size_t key_size = strlen(key);

   
    for(int k = 1; k <= key_size; k++)
    {
        int mod = 0;
        for(int i = 0; i < key_size; i++)
        {
            if (k == key[i] - '0')
            {
                mod = 1;
                break;
            }
        }
        if(!mod) return 0; 
    }
    return 1;
}

// Encrypt: write text row-wise, read column-wise in key order
static void encrypt(char *text ,char *key, size_t len_text)
{
    size_t string_size = len_text;
    size_t key_size = strlen(key);
    int row = string_size/key_size + (string_size%key_size > 0 ? 1 : 0);
    char **grid = malloc(sizeof(char*) * row);
   
    for(size_t i = 0; i < row; i++)
    {
        grid[i] = (char*)malloc(sizeof(char) * key_size);
        for(int j = 0; j < key_size; j++)
        {
            if((i * key_size + j) < string_size)
                grid[i][j] = text[i * key_size + j];
            else
                grid[i][j] = 'X'; // Паддинг (заполнитель) для пустых ячеек
        }
    }
    size_t k = 0;
    for(size_t j = 0; j < key_size; j++)
    {
        int fix = key[j] - '0';
        for(int i = 0; i < row; i++)
        {
            text[k] = grid[i][fix - 1];
            k++;
        }
    }
    for (size_t i = 0; i < row; i++) free(grid[i]);
    free(grid);
}

// Decrypt: write ciphertext column-wise in key order, read row-wise
static void decrypt(char *text ,char *key, size_t len_text)
{
    size_t string_size = len_text;
    size_t key_size = strlen(key);
    int row = string_size/key_size + (string_size%key_size > 0 ? 1 : 0);

    char **grid = malloc(sizeof(char*) * row);
    for(size_t i = 0; i < row; i++)
    {
        grid[i] = (char*)malloc(sizeof(char) * key_size);
    }
    size_t k = 0;
    for(size_t j = 0; j < key_size; j++)
    {
        int fix = key[j] - '0'; // Номер целевой колонки из ключа
        for(int i = 0; i < row; i++)
        {
            grid[i][fix - 1] = text[k]; // Кладем символ в нужную колонку
            k++;
        }
    }
    k = 0;
    for(size_t i = 0; i < row; i++)
    {
        for(size_t j = 0; j < key_size; j++)
        {
            text[k] = grid[i][j];
            k++;
        }
    }
    for (size_t i = 0; i < row; i++) free(grid[i]);
    free(grid);
}

// Export cipher interface for use in main.c
ColumnCipher column = {
    .encrypt = encrypt,
    .decrypt = decrypt,
    .check_key_format = check_key_format
};