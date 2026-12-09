# C - Hash tables

This project is part of the Holberton School low-level programming curriculum.
It introduces hash tables in C: how they work, how to build them, and how to
handle collisions using chaining (linked lists).

## Learning Objectives

- What a hash function is
- What a good hash function is
- What a hash table is, and how it works
- What a collision is and the main ways to handle it
- The advantages and drawbacks of using a hash table
- Common use cases of hash tables

## Requirements

- Allowed editors: `vi`, `vim`, `emacs`
- Compiled on Ubuntu 20.04 LTS using `gcc` with the flags
  `-Wall -Werror -Wextra -pedantic -std=gnu89`
- All files end with a new line
- Code follows the [Betty](https://github.com/holbertonschool/Betty) style
- No global variables
- No more than 5 functions per file
- All header files are include-guarded
- Memory is checked with `valgrind`

## Data Structures

```c
typedef struct hash_node_s
{
	char *key;
	char *value;
	struct hash_node_s *next;
} hash_node_t;

typedef struct hash_table_s
{
	unsigned long int size;
	hash_node_t **array;
} hash_table_t;
```

## Files

| File | Description |
|------|-------------|
| `hash_tables.h` | Header file with structures and function prototypes |
| `0-hash_table_create.c` | Creates a hash table |

## Tasks

| # | Function | Description |
|---|----------|-------------|
| 0 | `hash_table_create` | Creates a hash table |

## Function Prototypes

```c
hash_table_t *hash_table_create(unsigned long int size);
```

## Compilation

```bash
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 0-main.c 0-hash_table_create.c -o a
```

## Usage Example

```bash
$ ./a
0x238a010
```

## Memory Check

```bash
valgrind --leak-check=full ./a
```

## Author

Aisha Meteb - [GitHub](https://github.com/your-aishameteb-hub)
