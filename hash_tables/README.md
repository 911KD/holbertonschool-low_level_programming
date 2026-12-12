# Hash tables

This is my Holberton project about hash tables.
A hash table keeps key/value pairs in an array, and a hash function
turns each key into the index of the cell where the pair goes.
When two keys land in the same cell (a collision), the pairs are kept
in a linked list in that cell (chaining).

## Files

- `hash_tables.h` : the structs `hash_node_t` and `hash_table_t` and the prototypes
- `0-hash_table_create.c` : makes a new empty hash table
- `1-djb2.c` : the djb2 hash function, it turns a string into a big number

## How I compile

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 0-main.c 0-hash_table_create.c -o a
```
