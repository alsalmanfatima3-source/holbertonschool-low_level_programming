# Task 0 - AI Memory Visualizer

## Objective

This analysis explains stack frames, heap allocations,
pointer aliases, and object lifetimes in two C programs:

- stack_example.c
- aliasing_example.c

The programs were compiled with the provided Makefile
and executed normally, without Valgrind.

Memory addresses shown below were observed during
execution and may differ between program runs.

## 1. Stack Example

### Program structure

The program uses two important functions:

- walk_stack(depth, max_depth)
- dump_frame(label, depth)

The main function calls walk_stack(0, 3).

Each recursive invocation of walk_stack has its own
local marker variable.

The dump_frame function creates three local variables:

- local_int = 100 + depth
- local_buf[16]
- p_local = &local_int

These variables belong to dump_frame, not walk_stack.

### Execution sequence

The observed entry sequence was:

- enter depth 0
- enter depth 1
- enter depth 2
- enter depth 3

The observed exit sequence was:

- exit depth 3
- exit depth 2
- exit depth 1
- exit depth 0

This demonstrates last-in, first-out behavior
for recursive function calls.

### Observed values

| Depth | local_int | local_buf[0] | marker |
|-------|-----------|--------------|--------|
| 0 | 100 | A | 0 |
| 1 | 101 | B | 10 |
| 2 | 102 | C | 20 |
| 3 | 103 | D | 30 |

### Stack memory map

At maximum recursive depth, the active walk_stack
calls can be represented conceptually as:

    STACK
    +-------------------------+
    | walk_stack depth = 3    |
    | marker = 30             |
    +-------------------------+
    | walk_stack depth = 2    |
    | marker = 20             |
    +-------------------------+
    | walk_stack depth = 1    |
    | marker = 10             |
    +-------------------------+
    | walk_stack depth = 0    |
    | marker = 0              |
    +-------------------------+
    | main                    |
    +-------------------------+

During a dump_frame call, an additional temporary
stack frame exists.

For depth 3, that frame contains:

    dump_frame("enter", 3)
    +--------------------------+
    | local_int = 103          |
    | local_buf[0] = 'D'       |
    | p_local = &local_int     |
    +--------------------------+

The pointer p_local and the address of local_int
are equal during that call.

### Memory lifetime

- Each walk_stack marker remains valid while its
  corresponding recursive call is active.
- The local variables in dump_frame are valid only
  during that particular call to dump_frame.
- When dump_frame returns, its local variables
  are no longer valid.
- A later call to dump_frame creates new local
  variables, even if their addresses are reused.
- This example does not dynamically allocate heap
  memory using malloc.

### Evidence

At depth 0, the observed values included:

    &local_int = 0x7ffd019a6e34
    p_local   = 0x7ffd019a6e34
    local_int = 100

The matching addresses show that p_local points
to local_int during the function call.

## 2. Aliasing Example

### Allocation

The function make_numbers(5) allocates space for
five integers on the heap.

The values are initialized as:

    [0, 11, 22, 33, 44]

The function returns a pointer to the heap block.

The local pointer arr inside make_numbers goes out
of scope after the function returns, but the heap
allocation remains valid.

### Pointer assignment

The main function executes:

    a = make_numbers(n);
    b = a;

Both pointers refer to the same heap allocation.

### Memory map before free

    STACK                  HEAP

    a ---------+
               |
               +-------> [0, 11, 22, 33, 44]
               |
    b ---------+

There is one heap allocation, not two.

The observed addresses confirmed this:

    a = 0x55955cc4e6b0
    b = 0x55955cc4e6b0

Both a[2] and b[2] were 22 before free.

### Memory map after free(a)

    STACK                  HEAP

    a ---------+
               |
               +--X----> [FREED BLOCK]
               |
    b ---------+

The statement free(a) ends the lifetime of the
allocated heap object.

Both a and b retain pointer values associated
with the freed allocation.

Neither pointer may be dereferenced to access
the former array after the free operation.

### Invalid memory operations

The program then executes:

    printf("reading b[2]=%d", b[2]);

This reads an element of freed memory.

Classification: use-after-free / invalid read.

Next, the program executes:

    b[3] = 1234;

This writes to freed memory.

Classification: use-after-free / invalid write.

The following printf also evaluates b[3],
which constitutes another invalid read.

### Observed behavior

One execution printed:

    reading b[2]=-1579100148
    wrote b[3]=1234

These values do not prove that the operations
were valid.

Accessing an allocation after free causes
undefined behavior.

A program may appear to continue normally,
print unexpected values, or crash.

### Ownership

The program should establish which part of the
code is responsible for releasing the allocation.

Assigning b = a creates an alias, not a new
allocation and not a new independent ownership right.

The original allocation must not be accessed after
its lifetime has ended.

## 3. Critical Review of AI Explanation

### Initial AI-generated simplification

An initial simplified explanation suggested that
every recursion depth retained all the printed local
variables, including local_int and local_buf,
throughout the recursive execution.

### Why that explanation was misleading

Reviewing stack_example.c reveals that local_int,
local_buf, and p_local are defined inside dump_frame.

The dump_frame function returns before the next
recursive walk_stack call is made.

Therefore, those variables do not all remain
simultaneously alive across recursion depths.

The persistent variable in each walk_stack
invocation is marker.

### Corrected explanation

Each recursive walk_stack call has its own
active stack frame and marker.

Each call to dump_frame creates a separate,
short-lived frame with local_int, local_buf,
and p_local.

The dump_frame frame ends before execution
continues in walk_stack.

### Validation

This correction is based on:

1. Reading the actual source code.
2. Identifying where each variable is declared.
3. Following function calls and returns.
4. Comparing the explanation with observed output.

AI explanations were treated as hypotheses,
not authoritative evidence.

## 4. Conclusions

The stack example demonstrates recursive stack
frames and automatic variable lifetimes.

The aliasing example demonstrates how two pointers
can refer to one heap allocation.

Freeing the allocation invalidates subsequent
access through either alias.

The observed output must always be interpreted
together with the source code and C memory
lifetime rules.
