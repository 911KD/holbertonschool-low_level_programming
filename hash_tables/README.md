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
- `2-key_index.c` : finds the cell of the array where a key goes
- `3-hash_table_set.c` : adds a key and its value to the hash table (or updates the value if the key is already there)
- `4-hash_table_get.c` : finds the value of a key in the hash table
- `5-hash_table_print.c` : prints all the keys and values of the hash table
- `6-hash_table_delete.c` : frees the hash table and everything inside it
- `100-sorted_hash_table.c` : a sorted hash table, it also keeps the keys in a sorted list (like PHP) so it can print them in order or in reverse

## How I compile

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 0-main.c 0-hash_table_create.c -o a
```
