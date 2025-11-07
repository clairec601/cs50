# CS50 Lab 5
## CS50 Fall 25

### hashtable

A `hashtable` is an unordered collection of _(key, item)_ pairs. It acts just like a _set_, but is far more efficient for large collections.

### Usage

The *hashtable* module, defined in `hashtable.h` and implemented in `hashtable.c`, implements a hashtable of `const char*` keys and `void*` items, and exports 
the following functions:

```c
hashtable_t* hashtable_new(const int num_slots);
bool hashtable_insert(hashtable_t* ht, const char* key, void* item);
void* hashtable_find(hashtable_t* ht, const char* key);
void hashtable_print(hashtable_t* ht, FILE* fp, void (*itemprint)(FILE* fp, const char* key, void* item));
void hashtable_iterate(hashtable_t* ht, void* arg, void (*itemfunc)(void* arg, const char* key, void* item) );
void hashtable_delete(hashtable_t* ht, void (*itemdelete)(void* item) );
```

### Implementation

We implement this hashtable as an array of pointers to sets.
The *hashtable* itself is represented as a `struct hashtable` containing the array and the number of slots it contains.

To insert a new item in the hashtable we use the hash function provided in hash.h to get the index to insert into, then call set's insert method.

To find an item from the hashtable we again use the hash function to get the right index, then call set's find method, searching for the item by its key.
If the key is not in the hashtable, we return NULL instead. Otherwise, we return the item.

The `hashtable_print` method prints a little syntax around the list, and between items by calling set's print method on each hash slot, where it passes in `itemprint`.

The `hashtable_iterate` method loops through the array and calls set's iterate method on each hash slot, where it passes in `itemfunc`.

The `hashtable_delete` method loops through the array, calls set's delete method on each hash slot, and frees each item, passing in `itemdelete`.
It concludes by freeing the `struct hashtable`.

### Assumptions

No assumptions beyond those that are clear from the spec.

The `key` or `item` inserted cannot be NULL, and must indicate either error or empty hashtable.

Because of the semantics of a *hashtable*, we have great freedom in our implementation.

### Files

* `Makefile` - compilation procedure
* `hashtable.h` - the interface
* `hashtable.c` - the implementation
* `hashtabletest.c` - unit test driver

### Compilation

To compile, simply `make hashtable.o`.

### Testing

The `hashtabletest.c` program reads key, value pairs from stdin and puts them in a hashtable.
It tests a few errors and edge cases.

To test, simply `make test`.
