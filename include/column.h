

#ifndef COLUMN_H
#define COLUMN_H

// Объявляем структуру типа
typedef struct {
    void (*encrypt)(char *text,char *key,size_t len_text);  // Функция без ctx!
    void (*decrypt)(char *text,char *key, size_t len_text);
    int (*check_key_format)(char *key);
} ColumnCipher;

// Объявляем глобальный экземпляр (чтобы видеть в main)
extern ColumnCipher column;

#endif
