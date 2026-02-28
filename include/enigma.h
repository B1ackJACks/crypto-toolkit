#ifndef ENIGMA_H
#define ENIGMA_H

typedef struct {
    void (*rotors_init)(void);
    void (*rotors_configure_init)(void);
    int (*alph_index)(char symb);
    char (*rotors_crypt)(char symb);
    void (*switching_print_config)(void);
    void (*switching_panel_init)(void);
    void (*switching_configure_manual)(void);
    void (*switching_configure_random)(void);
    char (*switching_panel)(char symb);
    void (*Enigma_start)(char *text, size_t len_text);
} EnigmaCipher;

extern EnigmaCipher enigma;

#endif
