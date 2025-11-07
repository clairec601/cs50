# CS50 Lab 5
## CS50 Fall 25

### counters

A *counter set* is a set of counters, each distinguished by an integer _key_. It's a set - each _key_ can only occur once in the set - and it tracks a _counter_ for each _key_. 
It starts empty. Each time `counters_add` is called on a given _key_, the corresponding _counter_ is incremented. The current _counter_ value can be retrieved by asking for the 
relevant _key_.

### Usage

The *counters* module, defined in `counters.h` and implemented in `counters.c`, implements a counter set of `const int` keys with corresponding `const int` counts, and exports 
the following functions:

```c
counters_t* counters_new(void);
int counters_add(counters_t* ctrs, const int key);
int counters_get(counters_t* ctrs, const int key);
bool counters_set(counters_t* ctrs, const int key, const int count);
void counters_print(counters_t* ctrs, FILE* fp);
void counters_iterate(counters_t* ctrs, void* arg, void (*itemfunc)(void* arg, const int key, const int count));
void counters_delete(counters_t* ctrs);
```

### Implementation

We implement this counter set as a linked list.
The *counters* itself is represented as a `struct counters` containing a pointer to the head of the list; the head pointer is NULL when the counter set is empty.

Each node in the list is a `struct countersnode`, a type defined internally to the module.
Each countersnode includes a pointer to the `void* item` and a pointer to the next countersnode on the list.

To add a new item in the counter set we create a new countersnode to hold the `item`, and insert it at the head of the list if the
item is not already in the counter set. Otherwise, we increment the item's counter by 1. 

To get an item from the counter set we iterate through the list, looking for the correct key.
If the item is not in the counter set, we return 0. Otherwise, we return the counter associated with the key.

To set an item from the counter set we iterate through the list, looking for the correct key,
If the item is not in the counter set we create a counter for it and set it to the given value.
Otherwise, we update the counter for the key to the given value.


The `counters_print` method prints a little syntax around the list and between items.

The `counters_iterate` method calls the `itemfunc` function on each item by scanning the linked list.

The `counters_delete` method frees countersnodes as it proceeds.
It concludes by freeing the `struct counters`.

### Assumptions

No assumptions beyond those that are clear from the spec.

The key inserted cannot be less than 0, and must indicate either error or empty counter set.

Because of the semantics of a *counters*, we have great freedom in our implementation.

### Files

* `Makefile` - compilation procedure
* `counters.h` - the interface
* `counters.c` - the implementation
* `counterstest.c` - unit test driver

### Compilation

To compile, simply `make counters.o`.

### Testing

The `counterstest.c` program reads keys from stdin and stuffs them into a counter set.
It tests a few errors and edge cases.

To test, simply `make test`.
