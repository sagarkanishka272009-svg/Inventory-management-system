# Inventory Management System in C

A menu-driven intermediate-level project written in C. It uses structures, functions, arrays, searching, and file handling to manage product stock and preserve records between runs.

## Features
- Add products with unique IDs
- Display all products
- Search for a product by ID
- Update product details
- Delete products
- Calculate total inventory value
- Show low-stock products (quantity at or below 5)
- Save records in a text file

## Requirements
- GCC or another C compiler
- Terminal or Command Prompt

## Compile and run

**Linux / macOS**
```bash
gcc -std=c11 -Wall -Wextra -o inventory main.c
./inventory
```

**Windows (MinGW)**
```bash
gcc -std=c11 -Wall -Wextra -o inventory.exe main.c
inventory.exe
```

The program creates `inventory.txt` in the current working directory when products are saved. Keep that file beside the program when you run it again.

## Data format
Each record is stored as:
`ID|Name|Quantity|Price`

Product names cannot be empty or contain the `|` character.

## Concepts demonstrated
- Structures and arrays
- Functions and modular programming
- Loops and conditional statements
- File handling
- Searching, updating, and deleting records
- Basic input validation
