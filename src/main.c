/*
 * ============================================================================
 *  CRYPTO TOOLKIT - Multi-Cipher Encryption/Decryption Utility
 *  Version: 1.0.0
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h> 
#include <stdbool.h>
#include <getopt.h>
#include <locale.h>

#include "caesar.h"
#include "column.h"
#include "affine.h"
#include "enigma.h"
#include "viegener.h"

// Print encrypted result to stdout and optionally to file
void print_encrypt_result(char *text, const char* output_file, size_t len_text)
{
     printf("\n╔══════════════════════════════════════════════════════════╗\n");
            printf("║  ENCRYPTED RESULT:                                       ║\n");
            printf(" ══════════════════════════════════════════════════════════\n");
            printf("%s\n", text);
            printf("╚══════════════════════════════════════════════════════════╝\n");
    if(output_file)
    {
        FILE *file = fopen(output_file,"w");
    
        if(file){
        size_t written = fwrite(text, 1,len_text,file);
     
        fclose(file);
        }
    }
}


// Print decrypted result to stdout and optionally to file
void print_decrypt_result(char *text, const char *output_file, size_t len_text)
{
    
    printf("\n╔══════════════════════════════════════════════════════════╗\n");
    printf("║  DECRYPTED RESULT:                                       ║\n");
    printf(" ══════════════════════════════════════════════════════════\n");
    printf("%s\n", text);
    printf("╚══════════════════════════════════════════════════════════╝\n");
    if(output_file)
    {
        FILE *file = fopen(output_file,"w");
    
        if(file){
            size_t written = fwrite(text, 1,len_text,file);
            fclose(file);
        }
    }

}

// Clear stdin buffer after scanf to prevent input issues
void clean_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Get file size in bytes, returns -1 on error
long read_file(const char* filename){
    FILE* file = fopen(filename,"rb");
    if(!file) return -1;

    fseek(file,0,SEEK_END);
    long size = ftell(file);
    fclose(file);
    return size;
}

//main function
int main(int argc, char *argv[])
{
    // Initialize locale for proper character encoding support 
    setlocale(LC_ALL, "");

    bool column_in_act = false;
    bool caesar_in_act = false;
    bool enigma_in_act = false;
    bool affine_in_act = false;
    bool viegener_in_act = false;

    bool func_encrypt = false;
    bool func_decrypt = false;
    size_t string_size = 0;
    
    char *text = NULL;
    const char* input_text = NULL;
    const char* input_file = NULL;
    const char* output_file = NULL;

    static struct option long_options[] = {
        {"column", no_argument, 0, 'l'},
        {"caesar", no_argument, 0, 'c'},
        {"enigma", no_argument, 0, 'e'},
        {"affine", no_argument, 0,'a'},
        {"viegener", no_argument, 0,'v'},
        {"file",required_argument,0,'f'},
        {"enc",no_argument,0,'E'},
        {"dec",no_argument,0,'d'},
        {"text",required_argument,0,'t'},
        {"help",no_argument,0,'h'},
        {"output",required_argument,0,'o'},
        {0,0,0,0}
    };

    // Application Header 
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║              CRYPTO TOOLKIT v1.0.0                       ║\n");
    printf("║              AUTHOR: VSEVOLOD ZAG                        ║\n");
    printf("║         Multi-Cipher Encryption/Decryption Tool          ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n\n");

    int opt;
    int option_index = 0;

    while((opt = getopt_long(argc, argv, "lceavf:rdt:ho:", long_options, &option_index))!=-1)
    {
        switch(opt)
        {
            case 'l':
                column_in_act = true;
                break;
            case 'c':
                caesar_in_act = true;
                break;
            case 'e':
                enigma_in_act = true;
                break;
            case 'a':
                affine_in_act = true;
                break;
            case 'v':
                viegener_in_act = true;
                break;
            case 'E':
                func_encrypt = true;
                break;
            case 'd':
                func_decrypt = true;
                break;
            case 'o':
                output_file = optarg;
                break;

            case 'f':
                input_file = optarg;
                long file_size = read_file(input_file);
                if (file_size < 0) {
                    fprintf(stderr, "[ERROR] Cannot read file: %s\n", input_file);
                    return 1;
                }
                text = malloc(file_size + 1);
                if (!text) {
                    fprintf(stderr, "[ERROR] Memory allocation failed\n");
                    return 1;
                }
                FILE *file = fopen(input_file, "rb");
                if (!file) {
                    fprintf(stderr, "[ERROR] Cannot open file: %s\n", input_file);
                    free(text);
                    return 1;
                }
                string_size = fread(text, 1, file_size, file);
                //text[bytes_read] = '\0';
                fclose(file);
                break;
            case 't':
                text = malloc(strlen(optarg) + 1);
                if (!text) {
                    fprintf(stderr, "[ERROR] Memory allocation failed\n");
                    return 1;
                }
                input_text = optarg;
                strcpy(text, input_text);
                string_size = strlen(text);
                break;
            case 'h':
                printf("╔══════════════════════════════════════════════════════════╗\n");
                printf("║                      CRYPTO TOOLKIT                      ║\n");
                printf("║                         HELP MENU                        ║\n");
                printf("╠══════════════════════════════════════════════════════════╣\n");
                printf("║  USAGE: %s [OPTIONS]                               ║\n", argv[0]);
                printf("╠══════════════════════════════════════════════════════════╣\n");
                printf("║  CIPHER OPTIONS:                                         ║\n");
                printf("║    --column    (-l)  Column Transposition Cipher         ║\n");
                printf("║    --caesar    (-c)  Caesar Shift Cipher                 ║\n");
                printf("║    --enigma    (-e)  Enigma Machine Simulator            ║\n");
                printf("║    --affine    (-a)  Affine Mathematical Cipher          ║\n");
                printf("║    --viegener  (-v)  Vigenere Polyalphabetic Cipher      ║\n");
                printf("╠══════════════════════════════════════════════════════════╣\n");
                printf("║  OPERATION MODE:                                         ║\n");
                printf("║    --enc       (-E)  Encrypt mode (default)              ║\n");
                printf("║    --dec       (-d)  Decrypt mode                        ║\n");
                printf("╠══════════════════════════════════════════════════════════╣\n");
                printf("║  INPUT OPTIONS:                                          ║\n");
                printf("║    --file      (-f)  Read from file                      ║\n");
                printf("║    --text      (-t)  Provide text directly               ║\n");
                printf("╠══════════════════════════════════════════════════════════╣\n");
                printf("║  OUTPUT OPTIONS:                                         ║\n");
                printf("║    --output      (-o)  Output to file                    ║\n");
                printf("╠══════════════════════════════════════════════════════════╣\n");
                printf("║  EXAMPLES:                                               ║\n");
                printf("║    %s --caesar --enc --text \"HELLO\"                ║\n", argv[0]);
                printf("║    %s --viegener --dec --file message.txt          ║\n", argv[0]);
                printf("╚══════════════════════════════════════════════════════════╝\n");
                free(text);
                return 0; 
            case '?':
                fprintf(stderr, "[ERROR]known option or missing argument\n");
                fprintf(stderr, "Try '%s --help' for more information.\n", argv[0]);
                free(text);
                return 1; 
        }
    }
    
    /* Validate input source */
    if (!text) {
        fprintf(stderr, "[ERROR] No input provided. Use -f <file> or -t <text>\n");
        fprintf(stderr, "Try '%s --help' for more information.\n", argv[0]);
        return 1;
    }

    /* Check if any cipher was selected */
    if (!column_in_act && !caesar_in_act && !enigma_in_act && 
        !affine_in_act && !viegener_in_act) 
    {
        printf("[INFO] No cipher selected. Running interactive mode...\n");
        printf("╔══════════════════════════════════════════════════════════╗\n");
        printf("║              INTERACTIVE MODE MENU                       ║\n");
        printf("╠══════════════════════════════════════════════════════════╣\n");
        printf("║  Available Ciphers:                                      ║\n");
        printf("║    1. Caesar      - Simple letter shift                  ║\n");
        printf("║    2. Vigenere    - Polyalphabetic substitution          ║\n");
        printf("║    3. Column      - Transposition by columns             ║\n");
        printf("║    4. Affine      - Mathematical function based          ║\n");
        printf("║    5. Enigma      - Rotor machine simulation             ║\n");
        printf("╚══════════════════════════════════════════════════════════╝\n");
        free(text);
        return 0;
    }
    
    /* Display operation mode */
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║  Operation Mode: %-39s ║\n", func_encrypt ? "ENCRYPT" : "DECRYPT");
    printf("║  Input Source:   %-39s ║\n", input_file ? input_file : "Command Line");
    printf("╚══════════════════════════════════════════════════════════╝\n\n");

    /* === CAESAR CIPHER === */
    if (caesar_in_act) {
        printf("╔══════════════════════════════════════════════════════════╗\n");
        printf("║                    CAESAR CIPHER                         ║\n");
        printf("╠══════════════════════════════════════════════════════════╣\n");
        printf("║  Description: Each letter is shifted by a fixed amount   ║\n");
        printf("║  Usage: Enter a numeric key (e.g., 3 shifts A→D)         ║\n");
        printf("║  Example: Key=3, Text=\"ABC\" → \"DEF\"                  ║\n");
        printf("╚══════════════════════════════════════════════════════════╝\n");

        int key = 0;
        printf("\n[INPUT] Enter shift key (integer): ");
        if (scanf("%d", &key) != 1) {
            fprintf(stderr, "[ERROR] Invalid key format\n");
            clean_buffer();
            free(text);
            return 1;
        }
        clean_buffer();

        printf("[PROCESS] Applying Caesar cipher with key=%d...\n", key);
        
        if(func_encrypt) {
            caesar.encrypt(text, key,string_size);
            print_encrypt_result(text, output_file, string_size);
        }
        else if(func_decrypt) {
            caesar.decrypt(text, key, string_size);
            print_decrypt_result(text, output_file, string_size);
        }
        printf("\n");
        return 0;
    }
    
    /* === ENIGMA CIPHER === */
    else if (enigma_in_act) {
        printf("╔══════════════════════════════════════════════════════════╗\n");
        printf("║               ENIGMA M3(only Eng alphabet!)              ║\n");
        printf("╠══════════════════════════════════════════════════════════╣\n");
        printf("║  Description: WWII-era rotor encryption machine          ║\n");
        printf("║  Usage: Configure rotors and plugboard before encoding   ║\n");
        printf("║  Note: Same settings required for encryption/decryption  ║\n");
        printf("╚══════════════════════════════════════════════════════════╝\n");

        enigma.switching_panel_init();
        enigma.rotors_init();
        enigma.rotors_configure_init();

        int mod;
        printf("\n[CONFIG] Select configuration option:\n");
        printf("  1 - Configure switching panel (plugboard)\n");
        printf("  2 - Configure rotors\n");
        printf("  3 - Use default settings\n");
        printf("[INPUT] Your choice: ");
        
        if (scanf("%d", &mod) != 1) {
            fprintf(stderr, "[ERROR] Invalid selection\n");
            clean_buffer();
            free(text);
            return 1;
        }
        clean_buffer();

        switch (mod) {
        case 1:
            printf("[CONFIG] Switching panel setup:\n");
            printf("  1 - Manual configuration\n");
            printf("  2 - Random configuration\n");
            printf("[INPUT] Your choice: ");
            
            if (scanf("%d", &mod) != 1) {
                fprintf(stderr, "[ERROR] Invalid selection\n");
                free(text);
                return 1;
            }
            clean_buffer();
            
            if (mod == 1) {
                printf("[INFO] Enter plugboard connections manually...\n");
                enigma.switching_configure_manual();
                clean_buffer();
            } else if (mod == 2) {
                printf("[INFO] Generating random plugboard settings...\n");
                enigma.switching_configure_random();
                clean_buffer();
            }
            break;
        case 2:
            printf("[INFO] Configuring rotor positions...\n");
            enigma.rotors_configure_init();
            break;
        default:
            printf("[INFO] Using default Enigma configuration...\n");
            break;
        }

        printf("[PROCESS] Running Enigma encryption...\n");
        enigma.Enigma_start(text, string_size);
        
        printf("\n╔══════════════════════════════════════════════════════════╗\n");
        printf("║  ENIGMA OUTPUT:                                          ║\n");
        printf("╠══════════════════════════════════════════════════════════╣\n");
        printf("║  %s\n", text);
        printf("╚══════════════════════════════════════════════════════════╝\n\n");

        if(output_file)
        {
            FILE *file = fopen(output_file,"w+");
           fwrite(text,1,string_size,file);
           fclose(file);
        }
      
    }

    /* === AFFINE CIPHER === */
    else if(affine_in_act) {
        printf("╔══════════════════════════════════════════════════════════╗\n");
        printf("║                    AFFINE CIPHER                         ║\n");
        printf("╠══════════════════════════════════════════════════════════╣\n");
        printf("║  Description: E(x) = (a·x + b) mod 95 for printable ASCII║\n");
        printf("║  Usage: Enter keys (a, b); 'a' must be coprime to 95     ║\n");
        printf("║         (valid 'a': not divisible by 5 or 19, e.g. 1-4,  ║\n");
        printf("║          6-9, 11-14, 16-18, 20-24, ...)                  ║\n");
        printf("║  Example: a=3, b=4, Text=\" \" (space) → \"#\"               ║\n");
        printf("╚══════════════════════════════════════════════════════════╝\n");
        int key_1 = 0;
        int key_2 = 0;

        printf("\n[INPUT] Enter keys (a b): ");
        if (scanf("%d %d", &key_1, &key_2) != 2) {
            fprintf(stderr, "[ERROR] Invalid key format\n");
            clean_buffer();
            free(text);
            return 1;
        }
        clean_buffer();

        printf("[PROCESS] Applying Affine cipher with a=%d, b=%d...\n", key_1, key_2);
        
        if(func_encrypt) {
            affine.encrypt(text, key_1, key_2, string_size);
            print_encrypt_result(text,output_file,string_size);
        }
        else if(func_decrypt) {
            affine.decrypt(text, key_1, key_2, string_size);
            print_decrypt_result(text,output_file,string_size);
        }
        printf("\n");
        free(text);
        return 0;
    }

    /* === COLUMN TRANSPOSITION CIPHER === */
    else if(column_in_act) {
        printf("╔══════════════════════════════════════════════════════════╗\n");
        printf("║              COLUMN TRANSPOSITION CIPHER                 ║\n");
        printf("╠══════════════════════════════════════════════════════════╣\n");
        printf("║  Description: Rearranges text by writing in columns      ║\n");
        printf("║  Usage: Enter a numeric key representing column order    ║\n");
        printf("║  Example: Key=\"312\", Text=\"HELLO\" → writes in 3 cols     ║\n");
        printf("╚══════════════════════════════════════════════════════════╝\n");

        char key[100];
        char *ptr;
        
        START:
        printf("\n[INPUT] Enter column key (e.g., \"3124\"): ");
        if (!fgets(key, 100, stdin)) {
            fprintf(stderr, "[ERROR] Failed to read key\n");
            free(text);
            return 1;
        }
        ptr = strchr(key, '\n');
        if(ptr)
            *ptr = '\0';

        if(!column.check_key_format(key)) {
            printf("[ERROR] Invalid key format. Key must be numeric.\n");
            goto START;
        }

        printf("[PROCESS] Applying Column cipher with key=\"%s\"...\n", key);
        

        if(func_encrypt) {
            
            int key_size = strlen(key);
            int out_len = ((string_size+key_size - 1)/key_size)*key_size;
            text = realloc(text,out_len);
            column.encrypt(text, key, string_size);
            print_encrypt_result(text,output_file,string_size);
        }
        else if(func_decrypt) {
            column.decrypt(text, key, string_size);
            print_decrypt_result(text, output_file,string_size);
        }
        printf("\n");
        return 0;
    }

    /* === VIGENERE CIPHER === */
    else if(viegener_in_act) {
        printf("╔══════════════════════════════════════════════════════════╗\n");
        printf("║                    VIGENERE CIPHER                       ║\n");
        printf("╠══════════════════════════════════════════════════════════╣\n");
        printf("║  Description: Polyalphabetic substitution using keyword  ║\n");
        printf("║  Usage: Enter an alphabetic key (e.g., \"KEY\")            ║\n");
        printf("║  Example: Key=\"KEY\", Text=\"HELLO\" → \"RIJVS\"              ║\n");
        printf("╚══════════════════════════════════════════════════════════╝\n");

        char key[100];
        char *ptr;

        KEY_VIGENER:
        printf("\n[INPUT] Enter encryption key (alphabetic): ");
        if (!fgets(key, 100, stdin)) {
            fprintf(stderr, "[ERROR] Failed to read key\n");
            free(text);
            return 1;
        }
        ptr = strchr(key, '\n');
        if(ptr)
            *ptr = '\0';
        if(strlen(key)==0)
        {
            fprintf(stderr,"[ERROR] key can't size equal 0\n");
            goto KEY_VIGENER;
        }
        printf("[PROCESS] Applying Vigenere cipher with key=\"%s\"...\n", key);
        
        if(func_encrypt) {
            viegener.encrypt(text, key, string_size);
            print_encrypt_result(text,output_file,string_size);
        }
        else if(func_decrypt) {
            viegener.decrypt(text, key, string_size);
            print_decrypt_result(text,output_file,string_size);
        }
        printf("\n");
        free(text);
        return 0;
    }

    /* Cleanup */
    free(text);
    text = NULL;

    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║  [COMPLETE] Program finished successfully.               ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n\n");

    return 0;
}