# Memory Maps Analysis

## Program 1: aliasing_example

### What the program does
It allocates an array of 5 ints on the heap, makes a second pointer b
point to the same array, frees it, then keeps using b (a bug).

### Stack vs Heap
- Stack: variables a, b, n in main.
- Heap: one block of 20 bytes allocated by malloc.

### Aliasing
After `b = a;`, a and b hold the same address (0x1029499a0).
They are two separate variables on the stack (&a=0x16db6efd0,
&b=0x16db6efc8) but point to the same heap block.

### Lifetimes
- a, b, n: live from start of main to end of main.
- The heap block: lives from malloc to free(a).
- After free(a), b still holds 0x1029499a0, but that block no longer
  belongs to the program, so b is a dangling pointer.

### Observed behavior
Before free: b[2] = 22. After free: b[2] = 7.
The value changed after free. This is consistent with the allocator
writing its own data into the freed block, but I did not verify
the exact cause.
The program did not crash, but this is undefined behavior.


## Program 2: heap_example

### What the program does
It creates two Person structs (alice and bob) on the heap. Each Person
needs two heap blocks: one for the struct and one for the name text.
At the end, alice's name block is never freed (a deliberate leak).

### Stack vs Heap
- Stack: variables alice and bob in main.
- Heap: 4 blocks in total:
  - 0x100831c30: Person struct of alice
  - 0x100831c40: the text "Alice" (6 bytes)
  - 0x1008319a0: Person struct of bob
  - 0x1008319b0: the text "Bob" (4 bytes)

### Aliasing
There is no aliasing. alice and bob point to different blocks, and
alice->name and bob->name are different addresses too.

### Lifetimes
- alice, bob: live from start of main to end of main.
- Bob's two blocks: live from malloc in person_new to free in main.
- Alice's struct block: lives from malloc to free(p) in person_free_partial.
- Alice's name block ("Alice"): allocated in person_new, never freed.
  It lives until the program ends.

### The leak
person_free_partial(alice) runs only free(p). That frees the struct
block at 0x100831c30. Right at that moment, the only pointer to
0x100831c40 (alice->name, stored inside the struct) is lost, because
the struct memory no longer belongs to the program. Nothing can free
the "Alice" block anymore. Leak size: 6 bytes.

### Dangling pointers
After free(bob), the variable bob still holds 0x1008319a0 but that
block is no longer owned by the program. The program does not use bob
again, so there is no bug here.


## Program 3: stack_example

### What the program does
It calls walk_stack recursively with depth 0, 1, 2, 3. Each call creates
a new stack frame with its own marker variable. Inside each call,
dump_frame is called twice (once on "enter", once on "exit"). It creates
a temporary frame with local_int, local_buf and p_local.
There is no malloc, so the heap is empty.

### Stack vs Heap
- Stack: all frames (main, walk_stack x4, dump_frame).
- Heap: empty. The program never calls malloc.

### Stack state at depth=2 (before walk_stack(3) is called)
| Frame | Variable | Address | Value |
|-------|----------|---------|-------|
| main | (none) | - | - |
| walk_stack(0) | marker | 0x16f9befb4 | 0 |
| walk_stack(1) | marker | 0x16f9bef74 | 10 |
| walk_stack(2) | marker | 0x16f9bef34 | 20 |

Addresses are from one single run.

### Direction of stack growth
The addresses of marker decrease with each deeper call:
0x16f9befb4 (depth 0), 0x16f9bef74 (depth 1), 0x16f9bef34 (depth 2),
0x16f9beef4 (depth 3). Each step is 0x40 = 64 bytes. So on this machine
the stack grows toward lower addresses.

### Aliasing
Inside dump_frame, p_local holds the same address as &local_int
(for example 0x16f9bef18 at depth 1). So p_local and &local_int are
two names for the same variable. There is no aliasing between frames.

### Lifetimes
- marker at depth N: born when walk_stack(N) is entered, dies when
  walk_stack(N) returns. So marker at depth 3 dies first, depth 0 last.
- local_int, local_buf, p_local: born when dump_frame is entered, die
  when it returns. Each call creates new ones.
- Frames are destroyed in reverse order of creation (LIFO).

### Observed behavior
At [exit] depth=2, &marker is 0x16f9bef34 and marker is 20, the same
as at [enter] depth=2. The frame of walk_stack(2) stayed in the same
place while deeper calls ran and returned.


## AI Correction Example

### Tool used
Google Gemini

### Program analyzed
aliasing_example.c

### What the AI said
"the freed heap chunk often retains its old bytes immediately after
free(a), so b[2] commonly prints 22"

### Why it was misleading
The AI assumed Linux with glibc, where freed memory often keeps its old
contents. It did not know my machine and did not warn that the result
depends on the operating system's allocator. It also used a Linux-style
example address (0x5555555592a0).

### Correction
On my machine (macOS, Apple clang, arm64), b[2] printed 7, not 22, after
free(a). The allocator changed the contents of the freed block. The
correct statement is: after free(a), the value of b[2] is undefined and
depends on the allocator, so it cannot be predicted from the old value.

### How I verified it
I ran ./aliasing_example twice. Heap addresses differed between runs
(0x1050859a0 and 0x1029499a0) but both runs printed:
reading b[2]=7
The program also did not crash, which shows that undefined behavior can
look like it works.