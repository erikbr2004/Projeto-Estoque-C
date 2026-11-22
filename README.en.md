# Inventory System in C

![C](https://img.shields.io/badge/C-C99-00599C?style=flat-square&logo=c&logoColor=white)
![Platforms](https://img.shields.io/badge/platforms-Windows%20%7C%20Linux%20%7C%20WSL-lightgrey?style=flat-square)
![Build](https://img.shields.io/badge/build-GCC%20%7C%20MSVC-orange?style=flat-square)
![Status](https://img.shields.io/badge/status-in%20development-yellow?style=flat-square)
![Last commit](https://img.shields.io/github/last-commit/erikbr2004/Projeto-Estoque-C?style=flat-square)
![Repository size](https://img.shields.io/github/repo-size/erikbr2004/Projeto-Estoque-C?style=flat-square)

Leia em português: [README.md](README.md)

A command-line inventory control system written in pure C (C99).
Products are loaded from a text file (`product.txt`) into an in-memory
**doubly linked list**, where all registration, lookup and stock-movement
operations take place.

The code is cross-platform: it builds on Windows (Microsoft CRT secure
functions — `scanf_s`, `strcpy_s`, `_strupr_s`) and on Linux/WSL (the standard
equivalents), selected at compile time via `#ifdef _WIN32`.

---

## Features

| Option | Description |
| ------ | ----------- |
| `1` | Create a product (ID generated automatically) |
| `2` | Remove a product by ID |
| `3` | Look up products by name |
| `4` | Add/remove stock quantity of a product by ID |
| `5` | List all products |
| `6` | Calculate the average stock cost of a product by name |
| `0` | Exit the program |

Business rules enforced:

- The quantity can never go **negative**.
- The quantity can never exceed the product's **maximum quantity**
  (`maxQuantity`).
- Product names are normalized to **uppercase** on insertion, so name lookups
  are case-insensitive.

---

## Project structure

```
main.c        Entry point: opens product.txt and calls the menu
menu.c/.h     Text interface, reading of menu options and user input
product.c/.h  Product/ProductList model and all list operations
calc.c/.h     Stock calculations (average cost) and the my_strupr utility
action.c/.h   Legacy routines that manipulate the text file directly
product.txt   Product database (plain text, one product per line)
```

### Data model

```c
typedef struct product {
    int    id;
    char   name[50];
    float  price;
    int    maxQuantity;
    int    quantity;
    struct product* next;
    struct product* prev;
} Product;

typedef struct productList {
    Product* start;
    Product* end;
    size_t   size;
} ProductList;
```

### `product.txt` format

Each line follows exactly the format defined by `PRODUCT_FORMAT_OUT`
(`product.c`):

```
Id:     1, Name:                    Banana, Price: $   14.00, Max Quantity:   30, Quantity:   23
Id:     2, Name:                      Rice, Price: $   12.00, Max Quantity:   50, Quantity:   16
```

The file must exist before the program runs — it is opened in `r+` mode, and
the program exits with an error if the file is not found. If any line does not
follow this format, loading is aborted with the message
`Error loading products from file!` and the program exits, freeing the memory
already allocated.

---

## Building and running

### Linux / WSL (GCC)

```bash
gcc -std=c99 -Wall -Wextra -o program main.c menu.c product.c calc.c action.c && ./program
```

### Windows (MinGW / GCC)

```bash
gcc -std=c99 -Wall -Wextra -o program.exe main.c menu.c product.c calc.c action.c
```

### Windows (Visual Studio)

Create a console C/C++ project, add all the `.c` and `.h` files to it and build
as usual (F5). The `_s` variants are already used under `_WIN32`, so there is no
need to define `_CRT_SECURE_NO_WARNINGS`.

> The program reads `product.txt` from the **current working directory**. In
> Visual Studio, make sure the file is in the project directory or adjust the
> working directory in the debugging properties.

---

## Known limitations

- **Changes are not persisted.** The list is loaded from `product.txt` at
  startup, but no operation writes back to the file — on exit, everything that
  was created, removed or moved is lost. A save function is missing, to be
  called before `freeProdList(prodList)` in `menu()`.
- `action.c` contains the old implementation based on direct file manipulation
  and is **not used** by the current flow. `rmvProd()` even adds to the quantity
  instead of subtracting it.
- There is no validation of numeric input: a non-numeric value at the menu leaves
  `scanf` in an infinite loop. Names longer than 49 characters are truncated (no
  buffer overflow), but the rest of the line is read as the following fields.
- `criarProdIdList()` (creating a product with a given ID) is implemented but is
  not exposed in the menu.

## Next steps

- Save the list to `product.txt` on exit
- Generic search function
- ABC curve (`TODO` in `calc.h`)
- Robust validation of user input
