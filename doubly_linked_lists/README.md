# Doubly linked lists

This is my Holberton project about doubly linked lists.
In a doubly linked list every node knows the node after it (`next`)
and the node before it (`prev`).

## Files

- `lists.h` : the struct `dlistint_t` and the prototypes
- `0-print_dlistint.c` : prints all the numbers in the list and returns how many nodes there are
- `1-dlistint_len.c` : counts the nodes in the list and returns the number
- `2-add_dnodeint.c` : adds a new node at the start of the list
- `3-add_dnodeint_end.c` : adds a new node at the end of the list
- `4-free_dlistint.c` : frees all the nodes of the list
- `5-get_dnodeint.c` : returns the node at a given position (starting from 0)
- `6-sum_dlistint.c` : adds up all the numbers in the list
- `7-insert_dnodeint.c` : adds a new node at a given position (starting from 0)
- `8-delete_dnodeint.c` : deletes the node at a given position (starting from 0)

## How I compile

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 0-main.c 0-print_dlistint.c -o a
```
