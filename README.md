# Crypto Toolkit

**Multi-Cipher Encryption/Decryption Utility**

---

## What is this?

I built this for my cryptography lab course. It's a command-line tool that implements 5 classic encryption algorithms in C. Nothing fancy, just solid implementations with a clean TUI.

---

## Quick Specs

| | |
|---|---|
| **Language** | C (C11) |
| **Tested on** | Debian 13 Trixie (Kernel 6.11) |
| **Build** | GNU Make + GCC |
| **Interface** | Terminal (TUI) |

---

## Project Layout

```
crypto-lab/
├── Makefile
├── include/
│   ├── caesar.h
│   ├── column.h
│   ├── affine.h
│   ├── enigma.h
│   └── viegener.h
├── src/
│   ├── main.c
│   ├── caesar.c
│   ├── column.c
│   ├── affine.c
│   ├── enigma.c
│   └── viegener.c
└── README.md
```

---

## Building

```bash
git clone https://github.com/vsevolod-zag/crypto-lab.git
cd crypto-lab
make
./crypto --help
```

To clean:
```bash
make clean
```

---

## Usage

### Help
```bash
./crypto --help
```

### Caesar Cipher
```bash
# Encrypt
./crypto --caesar --enc --text "HELLO" --output out.txt

# Decrypt
./crypto --caesar --dec --file out.txt
```
You'll be prompted for the shift key (e.g., `3`).

---

### Column Transposition
```bash
# Encrypt
./crypto --column --enc --file input.txt --output encrypted.txt

# Decrypt
./crypto --column --dec --file encrypted.txt --output decrypted.txt
```
Enter a permutation key like `3124` when prompted.

---

### Affine Cipher
```bash
./crypto --affine --enc --text "SECRET" --output out.txt
```
Enter two keys when prompted:
- `a` — must be coprime to 95 (not divisible by 5 or 19)
- `b` — any integer

Valid `a` values: 1, 2, 3, 4, 6, 7, 8, 9, 11, 12...

---

### Vigenère
```bash
./crypto --viegener --enc --file message.txt --output encrypted.txt
```
Enter a keyword (e.g., `KEY`). Same keyword needed for decryption.

---

### Enigma
```bash
./crypto --enigma --enc --file input.txt --output encrypted.txt
```

This one's interactive. You'll configure:
1. **3 rotors** from 8 available (I-VIII)
2. **Plugboard** (manual or random)

⚠️ **Important:** For decryption, you must use the **exact same** rotor order and plugboard connections. If you use random plugboard during encryption, write down the pairs — you'll need to enter them manually when decrypting.

---

## How the Ciphers Work

| Cipher | Type | Key | Notes |
|--------|------|-----|-------|
| Caesar | Substitution | Integer shift | 95 printable ASCII chars |
| Column | Transposition | Digit permutation | Pads with 'X' if needed |
| Affine | Substitution | Two ints (a, b) | `a` must be coprime to 95 |
| Vigenère | Polyalphabetic | Keyword | More resistant to frequency analysis |
| Enigma | Rotor Machine | Rotors + Plugboard | A-Z only, symmetric encryption |

---

## Known Limitations

- **Enigma random plugboard** settings aren't saved — you need to manually note them for decryption
- **Column cipher** adds padding ('X') when text length isn't divisible by key length
- **Enigma** only handles uppercase English letters (A-Z)
- All other ciphers work with 95 printable ASCII characters (codes 32-126)

---

## Why I Made This

Mainly for learning. Wanted to understand how these classic algorithms actually work under the hood, not just use libraries. Also practiced modular C architecture with clean API separation.

Feel free to use it for your own labs or just mess around. If you find bugs, open an issue.

---

## Author

**Vsevolod Zag**

---

## License

Educational use. Do whatever you want with it.

---

<div align="center">

Made with C ☕

</div>