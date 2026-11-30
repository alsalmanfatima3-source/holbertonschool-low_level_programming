# Task 1 - Valgrind & AI Memory Tracer

## Objective

This analysis connects Valgrind diagnostics with
concrete memory behavior and object lifetimes.

## Heap Example - Memory Leak

Valgrind reported:

- Definitely lost: 6 bytes in 1 block.
- Allocation function: person_new.
- Allocation location: heap_example.c:21.
- Caller: main at heap_example.c:51.
- Error summary: 1 error from 1 context.

The program allocates a Person structure and
a separate name string for Alice.

The partial cleanup frees Alice's Person structure,
but not the dynamically allocated name.

The six-byte allocation containing "Alice" and
its terminating null character becomes unreachable.

Classification: definitely lost memory leak.

## Aliasing Example - Use-After-Free

The statements:

    a = make_numbers(n);
    b = a;

make a and b refer to the same heap allocation.

The statement:

    free(a);

ends the lifetime of that allocation.

Reading b[2] afterward is a use-after-free read.

Writing b[3] afterward is a use-after-free write.

Reading b[3] for printing is another
use-after-free read.

These are lifetime violations, not evidence
of a separate allocation for b.

## Critical Evaluation of AI

An incorrect hypothesis is that b requires
a separate free because it is another pointer.

This is false. The assignment b = a copies
an address without creating another allocation.

Calling free(b) after free(a) would attempt
to free the same allocation twice.

The correct explanation is that accesses
through b become invalid after free(a).

This interpretation was checked against the
pointer assignments and memory lifetime rules.

## Conclusion

The heap example demonstrates memory leakage
through incomplete deallocation.

The aliasing example demonstrates invalid
accesses after the lifetime of a shared heap
allocation has ended.

Valgrind evidence must be compared with the
actual source code before accepting conclusions.
