# Doubly Linked Lists

This project covers the implementation of doubly linked lists in C.

## Description

A doubly linked list is a data structure where each node contains
a value, a pointer to the next node, and a pointer to the previous node.

## Data Structure

```c
typedef struct dlistint_s
{
    int n;
    struct dlistint_s *prev;
    struct dlistint_s *next;
} dlistint_t;
```

## Files

| File | Description |
|------|-------------|
| `lists.h` | Header file with the struct and function prototypes |
| `0-print_dlistint.c` | Prints all elements of a `dlistint_t` list |

## Compilation

```bash
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 *.c -o dlist
```

## Author

Aisha Meteb
