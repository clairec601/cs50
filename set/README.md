# CS50 Lab 5
## CS50 Fall 25

### set

A *set* maintains an unordered collection of _(key,item)_ pairs; any given _key_ can only occur in the set once. It starts out empty and grows as the 
caller inserts new _(key,item)_ pairs. The caller can retrieve _items_ by asking for their _key_, but cannot remove or update pairs. Items are distinguished 
by their _key_.

### Usage

The *set* module, defined in `set.h` and implemented in `set.c`, implements a set of `const char*` keys and `void*` items, and exports the following functions:

```c
set_t* set_new(void);
bool set_insert(set_t* set, const char* key, void* item);
void* set_find(set_t* set, const char* key);
void set_print(set_t* set, FILE* fp, 
	       void (*itemprint)(FILE* fp, const char* key, void* item));
void set_iterate(set_t* set, void* arg, void (*itemfunc)(void* arg, const char* key, void* item) );
void set_delete(set_t* set, void (*itemdelete)(void* item) );
```

### Implementation

We implement this set as a linked list.
The *set* itself is represented as a `struct set` containing a pointer to the head of the list; the head pointer is NULL when the set is empty.

Each node in the list is a `struct setnode`, a type defined internally to the module.
Each setnode includes a pointer to the `void* item` and a pointer to the next setnode on the list.

To insert a new item in the set we create a new setnode to hold the `item`, and insert it at the head of the list. In the process of creating each new setnode, we also
allocate memory for the key string.

To find an item from the set we iterate through the list, looking for the correct key.
If the item is not in the set, we return NULL. Otherwise, we return the item.

The `set_print` method prints a little syntax around the list, and between items, but mostly calls the `itemprint` function on each item by scanning the linked list.

The `set_iterate` method calls the `itemfunc` function on each item by scanning the linked list.

The `set_delete` method calls the `itemdelete` function on each item by scanning the linked list, freeing setnodes as it proceeds. We also free the strings that represent
the key for each item, as it was allocated back in `set_insert`. It concludes by freeing the `struct set`.

### Assumptions

No assumptions beyond those that are clear from the spec.

The `key` or `item` inserted cannot be NULL, and must indicate either error or empty set.

Because of the semantics of a *set*, we have great freedom in our implementation.

### Files

* `Makefile` - compilation procedure
* `set.h` - the interface
* `set.c` - the implementation
* `settest.c` - unit test driver

### Compilation

To compile, simply `make set.o`.

### Testing

The `settest.c` program reads key, value pairs from stdin and stuffs them into a set.
It tests a few errors and edge cases.

To test, simply `make test`.
