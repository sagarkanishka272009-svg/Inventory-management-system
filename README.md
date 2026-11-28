# Product Inventory Management System (C)

A beginner-friendly menu-driven C project based on the notebook implementation. It stores up to **5 products** using arrays.

## Menu options
1. Add Product
2. Search Product by ID
3. Display All Products
4. Update Product Quantity
5. Exit

## Product details
Each product has:
- Product ID (`int`)
- Product Name (`char`)
- Product Price (`float`)
- Product Quantity (`int`)

## C concepts used
- Arrays
- `do-while` loop
- `switch` statement
- `for` loop
- `if-else` conditions
- Input and output using `scanf()` and `printf()`

## Compile and run

Using GCC:

```bash
gcc main.c -o inventory
./inventory
```

On Windows:

```bash
gcc main.c -o inventory.exe
inventory.exe
```

## Note
This version keeps product details in arrays while the program is running. The data is not saved after the program exits.
