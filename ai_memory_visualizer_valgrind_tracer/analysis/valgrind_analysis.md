# Valgrind Analysis

Environment: Ubuntu 22.04 (x86_64), gcc 11.4.0, Valgrind 3.18.1.
Command: valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes
Addresses come from single runs and change between runs. Task 1 maps were
made on macOS, so some values differ (see the note at the end).

## 1. heap_example

### Valgrind report
- 6 bytes in 1 blocks are definitely lost (heap_example.c:21, called from
  main at heap_example.c:51)
- total heap usage: 5 allocs, 4 frees
- ERROR SUMMARY: 1 errors from 1 contexts

### Classification
Memory leak, "definitely lost": leak due to lost ownership.

### Memory object involved
The 6-byte block holding the string "Alice", allocated by
`p->name = malloc(len + 1)` in person_new.

### Lifetime violation
person_free_partial(alice) runs only free(p). That frees the Person struct,
which was the only place storing the pointer alice->name. After that, no
variable holds the address of the "Alice" block, so it can never be freed.
The block should have died with the struct but stays allocated until exit.

### Link to Task 1
Matches the "The leak" section of memory_maps.md: 6 bytes, lost at free(p).
It is "definitely lost" and not "indirectly lost" because the struct itself
was freed (indirectly lost: 0).

## 2. aliasing_example

### Valgrind report
- Invalid read of size 4 at aliasing_example.c:42 (b[2])
- Invalid write of size 4 at aliasing_example.c:44 (b[3] = 1234)
- Invalid read of size 4 at aliasing_example.c:45 (b[3])
- Each says: address is inside a block of size 20 free'd at line 38,
  alloc'd at make_numbers (line 12), called from main (line 30).
- ERROR SUMMARY: 3 errors from 3 contexts. No leaks (2 allocs, 2 frees).

### Classification
Three use-after-free errors: two reads and one write.

### Memory object involved
The 20-byte heap block (5 ints) allocated in make_numbers. Offsets: b[2] is
8 bytes inside the block, b[3] is 12 bytes inside.

### Lifetime violation
The block lives from malloc (line 12) to free(a) (line 38). b is an alias
of a (same address). free(a) ended the block's lifetime, but b still held
its address, so b became a dangling pointer. Lines 42, 44 and 45 access the
block after its lifetime ended. The three errors are separate: different
lines, and one of them is a write.

### Link to Task 1
Matches the Lifetimes and Aliasing sections of memory_maps.md. No double
free: the block was freed once.

## 3. crash_example

### Valgrind report
- Invalid write of size 4 at crash_example.c:32
- Address 0x0 is not stack'd, malloc'd or (recently) free'd
- Process terminated by SIGSEGV (signal 11)
- 4,096 bytes in 1 blocks still reachable (allocated inside puts)

### Classification
Null pointer dereference (write through a NULL pointer). Not a
use-after-free: no block ever existed.

### Memory object involved
None. The pointer nums holds NULL (0x0).

### Lifetime violation
In main, n = 0, so allocate_numbers returns NULL at its check
`if (n <= 0) return NULL;` before any malloc. main does not check the
return value and executes nums[0] = 42, writing to address 0x0.
The cause is an unchecked return value.

### The 4,096-byte block
Not a leak from the program. The C library allocated it inside puts
(crash_example.c:27) as an output buffer. It is "still reachable" because
the library still holds a pointer to it. It was not freed because the
program was killed by SIGSEGV before normal exit.