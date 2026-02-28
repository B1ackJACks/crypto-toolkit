#ifndef VIEGENER_H
#define VIEGENER_H

typedef struct {
	int (*alph_index)(char symb);
	void (*encrypt)(char *text,char *key,size_t len_text);
	void (*decrypt)(char *text,char *key,size_t len_text);
}ViegCipher ;
extern ViegCipher viegener;
#endif

