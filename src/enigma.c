/*
 * ============================================================================
 *  ENIGMA CIPHER MODULE - WWII Rotor Machine Simulation
 *  Version: 1.0.0
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include "enigma.h"



/* ============================================================================
 *  UTILITY FUNCTIONS
 * ============================================================================ */

static void clean_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ============================================================================
 *  ENIGMA COMPONENTS - ROTOR DEFINITIONS
 * ============================================================================ */

const char *R1 = "EKMFLGDQVZNTOWYHXUSPAIBRCJ";
const char *R2 = "AJDKSIRUXBLHWTMCQGZNPYFVOE";
const char *R3 = "BDFHJLCPRTXVZNYEIWGAKMUSQO";
const char *R4 = "ESOVPZJAYQUIRHXLNFTGKDCMWB";
const char *R5 = "VZBRGITYUPSDNHLXAWMJQOFECK";
const char *R6 = "JPGVOUMFYQBENHZRDKASXLICTW";
const char *R7 = "NZJHGRCXMYSWBOUFAIVLPEKQDT";
const char *R8 = "FKQHTLXOCBJSPDZRAMEWNIUYGV";

const char *reflector = "YRUHQSLDPXNGOKMIEBFZCWVJAT";
 
const char* rotors_chooser[8];
static const char *alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

#define ALPHABET_SIZE 26

/* ============================================================================
 *  DATA STRUCTURES
 * ============================================================================ */

typedef struct rotors {
    const char* rotors;
    int stepp;
} rotors;

struct rotors action_rotors[3];

typedef struct symb_node {
    char symb;
    struct symb_node *replace;
} symb_node;

symb_node switch_panel[ALPHABET_SIZE];
/* ============================================================================
 *  ROTOR FUNCTIONS
 * ============================================================================ */

// Loading 8 historical rotors (I-VIII) into the selection array
void rotors_init()
{
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║              ENIGMA - ROTOR INITIALIZATION               ║\n");
    printf("╠══════════════════════════════════════════════════════════╣\n");
    printf("║  Loading 8 historical Enigma rotors (I-VIII)...          ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n\n");

    rotors_chooser[0] = R1;
    rotors_chooser[1] = R2;
    rotors_chooser[2] = R3;
    rotors_chooser[3] = R4;
    rotors_chooser[4] = R5;
    rotors_chooser[5] = R6;
    rotors_chooser[6] = R7;
    rotors_chooser[7] = R8;

    printf("[OK] All rotors loaded successfully.\n\n");
}

// User selection of 3 rotors out of 8 and reset of their positions
void rotors_configure_init()
{
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║           ENIGMA ROTOR CONFIGURATION MENU                ║\n");
    printf("╠══════════════════════════════════════════════════════════╣\n");
    printf("║  INSTRUCTIONS:                                           ║\n");
    printf("║  • Select 3 rotors from the list below (1-8)             ║\n");
    printf("║  • Enter three numbers separated by spaces               ║\n");
    printf("║  • Example: 1 2 3  (selects rotors I, II, III)           ║\n");
    printf("║  • Same configuration needed for encrypt AND decrypt     ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n\n");

    printf("Available Rotors:\n");
    printf("┌────┬──────────────────────────────────────────────┐\n");
    printf("│ ID │ Rotor Wiring                                 │\n");
    printf("├────┼──────────────────────────────────────────────┤\n");

    for(int i = 0; i < 8; i++) {
        printf("│ R%-1d │ %s                   │\n", i+1, rotors_chooser[i]);
    }

    printf("└────┴──────────────────────────────────────────────┘\n\n");

    int a, b, c;

    Enter:
    printf("[INPUT] Enter 3 rotor numbers (1-8): ");
    
    if(scanf("%d %d %d", &a, &b, &c) != 3) {
        clean_buffer();
        printf("[ERROR] Invalid input. Please enter 3 numbers.\n\n");
        goto Enter;
    }
  
    if(!(a > 0 && a < 9) || !(b > 0 && b < 9) || !(c > 0 && c < 9)) {
        printf("[ERROR] Invalid selection. Numbers must be 1-8 only.\n\n");
        goto Enter;
    }

    action_rotors[0].rotors = rotors_chooser[a-1];
    action_rotors[0].stepp = 0;

    action_rotors[1].rotors = rotors_chooser[b-1];
    action_rotors[1].stepp = 0;

    action_rotors[2].rotors = rotors_chooser[c-1];
    action_rotors[2].stepp = 0;

    printf("\n");
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║  CONFIGURATION SUCCESSFUL                                ║\n");
    printf("╠══════════════════════════════════════════════════════════╣\n");
    printf("║  Rotor 1: R%-2d (Position: %02d)                             ║\n", a, action_rotors[0].stepp);
    printf("║  Rotor 2: R%-2d (Position: %02d)                             ║\n", b, action_rotors[1].stepp);
    printf("║  Rotor 3: R%-2d (Position: %02d)                             ║\n", c, action_rotors[2].stepp);
    printf("╚══════════════════════════════════════════════════════════╝\n\n");
}

static int alph_index(char symb)
{
    if (symb > 91)
        symb -= 32;
    for(int i = 0; i < 27; i++) {
        if(alphabet[i] == symb)
            return i;
    }
    return -1;
}
/*
  Encryption core: rotor shift → forward pass → reflector → reverse pass
  Returns an encrypted character
 */
char rotors_crypt(char symb)
{
    // Step rotors BEFORE encryption
    action_rotors[0].stepp = (action_rotors[0].stepp + 1) % 26;
    if (action_rotors[0].stepp == 0) {
        action_rotors[1].stepp = (action_rotors[1].stepp + 1) % 26;
        if (action_rotors[1].stepp == 0) {
            action_rotors[2].stepp = (action_rotors[2].stepp + 1) % 26;
        }
    }

    // Forward path through rotors
    symb = action_rotors[0].rotors[(alph_index(symb) + action_rotors[0].stepp) % 26];
    symb = action_rotors[1].rotors[(alph_index(symb) + action_rotors[1].stepp) % 26];
    symb = action_rotors[2].rotors[(alph_index(symb) + action_rotors[2].stepp) % 26];

    // Reflector
    symb = reflector[alph_index(symb)];

    // Backward path through rotors
    for (int i = 2; i >= 0; i--) {
        for (int j = 0; j < 26; j++) {
            int pos = (j + action_rotors[i].stepp) % 26;
            if (action_rotors[i].rotors[pos] == symb) {
                symb = alphabet[j];
                break;
            }
        }
    }

    return symb;
}

/* ============================================================================
 *  PLUGBOARD (SWITCHING PANEL) FUNCTIONS
 * ============================================================================ */

// Печать активных соединений коммутационной панели
void switching_print_config() {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║              PLUGBOARD CONFIGURATION                     ║\n");
    printf("╠══════════════════════════════════════════════════════════╣\n");
    printf("║  Active Connections (paired letters are swapped):        ║\n");
    printf("╠══════════════════════════════════════════════════════════╣\n");

    for (int i = 0; i < 26; i++) {
        if (&switch_panel[i] <= switch_panel[i].replace) {
            printf("║                         %c <-> %c                          ║\n", 
                   alphabet[i], switch_panel[i].replace->symb);
        }
    }

    printf("╚══════════════════════════════════════════════════════════╝\n\n");
}

// Initialization of the panel: all symbols are connected to themselves (replacement is disabled)
void switching_panel_init(void)
{
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║           PLUGBOARD INITIALIZATION                       ║\n");
    printf("╠══════════════════════════════════════════════════════════╣\n");
    printf("║  Reset all connections to default (no swaps)...          ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n\n");

    for(int i = 0; i < ALPHABET_SIZE; i++) {
        switch_panel[i].symb = alphabet[i];
        switch_panel[i].replace = &switch_panel[i];
    }

    printf("[OK] Plugboard initialized.\n\n");
}

// Manual configuration of the switching panel
void switching_configure_manual() {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║         MANUAL PLUGBOARD CONFIGURATION                   ║\n");
    printf("╠══════════════════════════════════════════════════════════╣\n");
    printf("║  INSTRUCTIONS:                                           ║\n");
    printf("║  • For each letter, enter a partner to connect           ║\n");
    printf("║  • Press ENTER to skip (no connection for that letter)   ║\n");
    printf("║  • Connections are symmetric (A->B means B->A)           ║\n");
    printf("║  • Maximum 13 cable connections allowed                  ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n\n");

    char buf[10];
    switching_panel_init();

    for (int i = 0; i < 26; i++) {
        if (switch_panel[i].replace != &switch_panel[i]) continue;

        printf("[INPUT] :%c link with (Enter - skip): ", alphabet[i]);
        
        if (!fgets(buf, sizeof(buf), stdin)) break;
        
        if (buf[0] == '\n') continue;

        char target;
        if(buf[0] > 96 && buf[0] < 123)
            target = buf[0] - 32;
        else
            target = buf[0];
        
        int j = strchr(alphabet, target) - alphabet;
        
        if (j >= 0 && j < 26 && i != j) {
            switch_panel[i].replace = &switch_panel[j];
            switch_panel[j].replace = &switch_panel[i];
            printf("[OK] Connected %c <-> %c\n", alphabet[i], alphabet[j]);
        } else {
            printf("[WARN] Invalid connection.\n");
        }
    }

    switching_print_config();
}
//Automatic configuration of the switching panel
void switching_configure_random() {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║         RANDOM PLUGBOARD CONFIGURATION                   ║\n");
    printf("╠══════════════════════════════════════════════════════════╣\n");
    printf("║  Generating random cable connections...                  ║\n");
    printf("║  Creating 10 random pairs (20 letters)                   ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n\n");

    int indices[26];
    for (int i = 0; i < 26; i++) indices[i] = i;
    
    // Fisher-Yates shuffle
    for (int i = 25; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = indices[i]; indices[i] = indices[j]; indices[j] = tmp;
    }

    // Create pairs (10 cables = 20 letters)
    for (int i = 0; i < 20; i += 2) {
        int a = indices[i], b = indices[i+1];
        switch_panel[a].replace = &switch_panel[b];
        switch_panel[b].replace = &switch_panel[a];
    }

    printf("[OK] Random configuration generated.\n");
    switching_print_config();
}
//
char switching_panel(char symb)
{
    for(int i = 0; i < ALPHABET_SIZE; i++) {
        if(switch_panel[i].symb == symb)
            return switch_panel[i].replace->symb;
    }
    return symb;
}

/* ============================================================================
 *  MAIN ENCRYPTION FUNCTION
 * ============================================================================ */


//The main function of encryption
void Enigma_start(char *text, size_t len_text)
{
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║              ENIGMA ENCRYPTION PROCESS                   ║\n");
    printf("╠══════════════════════════════════════════════════════════╣\n");
    printf("║  Processing text through Enigma machine...               ║\n");
    printf("║                                                          ║\n");
    printf("║  Encryption Path (per character):                        ║\n");
    printf("║    1. Plugboard (input substitution)                     ║\n");
    printf("║    2. Rotor I → Rotor II → Rotor III                     ║\n");
    printf("║    3. Reflector (UKW)                                    ║\n");
    printf("║    4. Rotor III → Rotor II → Rotor I (reverse)           ║\n");
    printf("║    5. Plugboard (output substitution)                    ║\n");
    printf("║                                                          ║\n");
    printf("║  NOTE: Same process for encryption AND decryption        ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n\n");

    for(int i = 0; i < len_text; i++) {
        if(text[i]>64 && text[i]<91 || text[i]>96 && text[i]<123){
        text[i] = switching_panel(text[i]);
        text[i] = rotors_crypt(text[i]);
        text[i] = switching_panel(text[i]);
        }
    }
}

/* ============================================================================
 *  ENIGMA INTERFACE STRUCTURE
 * ============================================================================ */

EnigmaCipher enigma = {
    .rotors_init = rotors_init,
    .rotors_configure_init = rotors_configure_init,
    .alph_index = alph_index,
    .rotors_crypt = rotors_crypt,
    .switching_print_config = switching_print_config,
    .switching_panel_init = switching_panel_init,
    .switching_configure_manual = switching_configure_manual,
    .switching_configure_random = switching_configure_random,
    .switching_panel = switching_panel,
    .Enigma_start = Enigma_start
};