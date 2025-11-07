/* 
 * counters.c - CS50 'counters' module
 *
 * see counters.h for more information.
 *
 * David Kotz, April 2016, 2017, 2019, 2021
 * Claire Chang
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "counters.h"
#include "mem.h"

/**************** file-local global variables ****************/
/* none */

/**************** local types ****************/
typedef struct countersnode {
  int key;
  int count;
  struct countersnode *next;       // link to next node
} countersnode_t;

/**************** global types ****************/
typedef struct counters {
  struct countersnode *head;       // head of the list of items in counters
} counters_t;

/**************** global functions ****************/
/* that is, visible outside this file */
/* see counters.h for comments about exported functions */

/**************** local functions ****************/
/* not visible outside this file */
static countersnode_t* countersnode_new(const int key, const int count);

/**************** counters_new() ****************/
/* see counters.h for description */
counters_t*
counters_new(void)
{
  counters_t* ctrs = mem_malloc(sizeof(counters_t));

  if (ctrs == NULL) {
    return NULL;              // error allocating counters
  } else {
    // initialize contents of counters structure
    ctrs->head = NULL;
    return ctrs;
  }
}

/**************** counters_add() ****************/
/* see counters.h for description */
int
counters_add(counters_t* ctrs, const int key)
{
  int counter; // either will be 1 if new or whatever the updated count value is
  if (ctrs != NULL && key >= 0) {
    if (counters_get(ctrs, key) == 0){
      countersnode_t* new = countersnode_new(key, 1); // initialize counter to 1
      // add it to the head of the list
      new->next = ctrs->head;
      ctrs->head = new;
      counter = 1;
    } else {
      for (countersnode_t* node = ctrs->head; node != NULL; node = node->next) {
        if (node->key == key){ // once right key is found
          counter = node->count++; // increment counter
        }
      }
    }
  }
  return counter;

#ifdef MEMTEST
  mem_report(stdout, "After counters_insert");
#endif
}


/**************** countersnode_new ****************/
/* Allocate and initialize a countersnode */
static countersnode_t*  // not visible outside this file
countersnode_new(const int key, const int count)
{
  countersnode_t* node = mem_malloc(sizeof(countersnode_t));

  if (node == NULL) {
    // error allocating memory for node
    return NULL;
  } else {
    node->key = key;
    node->count = count;
    node->next = NULL;
    return node;
  }
}

/**************** counters_get() ****************/
/* see counters.h for description */
int
counters_get(counters_t* ctrs, const int key)
{
  if (ctrs == NULL) {
    return 0;              // bad counters
  } else {
    for (countersnode_t* node = ctrs->head; node != NULL; node = node->next) {
      if (node->key == key){ // once right key is found
	return node->count;
      }
    }
  }
  return 0;
}

/**************** counters_set() ****************/
/* see counters.h for description */
bool
counters_set(counters_t* ctrs, const int key, const int count){
  if (ctrs == NULL || key < 0 || count < 0){
    return false;
  }
  else {
     if (counters_get(ctrs, key) == 0){
       countersnode_t* new = countersnode_new(key, count); // initialize counter to count
       // add it to the head of the list
       new->next = ctrs->head;
       ctrs->head = new;
     }
     else {
       for (countersnode_t* node = ctrs->head; node != NULL; node = node->next) {
         if (node->key == key){
           node->count = count; // set counter equal to count
	   break;
         }
       }
     }
    return true;
  }
}


/**************** counters_print() ****************/
/* see counters.h for description */
void
counters_print(counters_t* ctrs, FILE* fp)
{
  if (fp != NULL) {
    if (ctrs != NULL) {
      fputc('{', fp);
      for (countersnode_t* node = ctrs->head; node != NULL; node = node->next) {
        // print this node
        fprintf(fp, "{%d, %d}", node->key, node->count);
        fputc(',', fp);
      }
      fputc('}', fp);
    } else {
      fputs("(null)", fp);
    }
  }
}

/**************** counters_iterate() ****************/
/* see counters.h for description */
void
counters_iterate(counters_t* ctrs, void* arg, void (*itemfunc)(void* arg, const int key, const int count) )
{
  if (ctrs != NULL && itemfunc != NULL) {
    // call itemfunc with arg, on each item
    for (countersnode_t* node = ctrs->head; node != NULL; node = node->next) {
      (*itemfunc)(arg, node->key, node->count);
    }
  }
}

/**************** counters_delete() ****************/
/* see counters.h for description */
void
counters_delete(counters_t* ctrs)
{
  if (ctrs != NULL) {
    for (countersnode_t* node = ctrs->head; node != NULL; ) {
      countersnode_t* next = node->next;     // save next
      mem_free(node);      // delete node's item
      node = next;                      // and move on to next
    }
    mem_free(ctrs);
  }

#ifdef MEMTEST
  mem_report(stdout, "End of counters_delete");
#endif
}
