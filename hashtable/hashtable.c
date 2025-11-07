/*
 * hashtable.c - CS50 'hashtable' module
 *
 * see hashtable.h for more information.
 *
 * David Kotz, April 2016, 2017, 2019, 2021
 * Claire Chang
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "hashtable.h"
#include "hash.h"
#include "set.h"
#include "mem.h"

/**************** file-local global variables ****************/
/* none */

/**************** local types ****************/

/**************** global types ****************/
typedef struct hashtable {
  int num_slots;
  set_t** slots;
} hashtable_t;

/**************** global functions ****************/
/* that is, visible outside this file */
/* see hashtable.h for comments about exported functions */

/**************** local functions ****************/
/* not visible outside this file */

/**************** hashtable_new() ****************/
/* see hashtable.h for description */
hashtable_t*
hashtable_new(const int num_slots)
{
  hashtable_t* hashtable = mem_malloc(sizeof(hashtable_t));

  if (hashtable == NULL) {
    return NULL;              // error allocating hashtable
  } else {
    // initialize contents of hashtable structure
    hashtable->num_slots = num_slots;
    hashtable->slots = mem_malloc(sizeof(set_t*) * num_slots); // allocate memory for array of set pointers
    for (int h = 0; h < num_slots; h++){
      hashtable->slots[h] = set_new(); // empty sets
    }
    return hashtable;
  }
}

/**************** hashtable_insert() ****************/
/* see hashtable.h for description */
bool
hashtable_insert(hashtable_t* ht, const char* key, void* item)
{
  if (ht == NULL || key == NULL || item == NULL || hashtable_find(ht, key) != NULL) {
    return false;
  } else {
    // determine hash mod and insert at that index
    unsigned long index = hash_jenkins(key, ht->num_slots);
    set_insert(ht->slots[index], key, item);
    return true;
  }

#ifdef MEMTEST
  mem_report(stdout, "After hashtable_insert");
#endif
}

/**************** hashtable_find() ****************/
/* see hashtable.h for description */
void*
hashtable_find(hashtable_t* ht, const char* key)
{
  if (ht == NULL || key == NULL) {
    return NULL;              // bad hashtable
  } else {
    unsigned long index = hash_jenkins(key, ht->num_slots);
    if (index < 0 || index > ht->num_slots){
      return NULL;
    }
    else {
      return set_find(ht->slots[index], key); // use hash mod as index to search for key in the appropriate set
    }
  }
}

/**************** hashtable_print() ****************/
/* see hashtable.h for description */
void
hashtable_print(hashtable_t* ht, FILE* fp, void (*itemprint)(FILE* fp, const char* key, void* item) )
{
  if (fp != NULL) {
    if (ht != NULL) {
      fputc('{', fp);
      for (int h = 0; h < ht->num_slots; h++){
        if (itemprint != NULL) {
          set_print(ht->slots[h], fp, itemprint); // call set_print to print each slot
          fputc('\n', fp); // one line per hash slot
        }
	else {
	  fputc('\n', fp);   // one line per hash slot, with no items
	}
      }
      fputc('}', fp);
    } else {
      fputs("(null)", fp);
    }
  }
}

/**************** hashtable_iterate() ****************/
/* see hashtable.h for description */
void
hashtable_iterate(hashtable_t* ht, void* arg, void (*itemfunc)(void* arg, const char* key, void* item) )
{
  if (ht != NULL && itemfunc != NULL) {
    // call itemfunc with arg, on each item
    for (int h = 0; h < ht->num_slots; h++) {
      set_iterate(ht->slots[h], arg, itemfunc);
    }
  }
}

/**************** hashtable_delete() ****************/
/* see hashtable.h for description */
void
hashtable_delete(hashtable_t* ht, void (*itemdelete)(void* item) )
{
  if (ht != NULL) {
    for (int h = 0; h < ht->num_slots; h++) {
      set_delete(ht->slots[h], itemdelete);
    }
    mem_free(ht->slots); // free memory associated with slots array
    mem_free(ht);	 // free memory associated with hashtable struct
  }

#ifdef MEMTEST
  mem_report(stdout, "End of hashtable_delete");
#endif
}
