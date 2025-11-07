/*
 * settest.c - test program for CS50 set module
 * largely inspired by bag's test file
 *
 * usage: read keys and values from stdin, each on one line
 *
 * This program is a "unit test" for the set module.
 *
 * Claire Chang
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "set.h"
#include "file.h"
#include "mem.h"

static void entryprint(FILE* fp, const char* key, void* item);
static void entrydelete(void* item);
static void entrycount(void* arg, const char* key, void* item);

/* **************************************** */
int main()
{
  set_t* set1 = NULL;           // one set
  char* entrykey = NULL;        // a key in the set
  char* entryvalue = NULL;	// a value in the set
  char* entry = NULL;  		// an entry in the set
  int entriescount = 0;         // number of entries put in the set
  int setcount = 0;             // number of entries found in a set
  int linecount = 0;		// used for testing user input

  printf("Create first set...\n");
  set1 = set_new();

  // testing with null
  if (set1 == NULL) {
    fprintf(stderr, "set_new failed for set1\n");
    return 1;
  }

  printf("\nTest with null set, good key, good value...\n");
  set_insert(NULL, "Dartmouth", "College");
  printf("test with null key and value...\n");
  set_insert(set1, NULL, NULL);
  printf("test with null set, null key, null value...\n");
  set_insert(NULL, NULL, NULL);

  printf("\nCount (should be zero): ");
  setcount = 0;
  set_iterate(set1, &setcount, entrycount);
  printf("%d\n", setcount);

  printf("\nTesting set_insert...\n");
  printf("\nEnter each key on a new line. Then, enter its corresponding value on a new line...\n");
  // read lines from stdin
  entriescount = 0;

  char* k = NULL;
  char* v = NULL;

  while (!feof(stdin)) {
    entry = file_readLine(stdin);
    if (entry != NULL) {
      if (k == NULL){
        k = entry;
      } else {
        v = entry;
      }

      if (k != NULL && v != NULL) {
        // consulted AI to figure out strcpy logic
        if (entrykey != NULL) {
	  free(entrykey);
        }
        if (entryvalue != NULL) {
          free(entryvalue);
        }

        entrykey = malloc(strlen(k) + 1);
        if (entrykey != NULL) {
          strcpy(entrykey, k);
        }
        entryvalue = malloc(strlen(v) + 1);
        if (entryvalue != NULL) {
          strcpy(entryvalue, v);
        }

        set_insert(set1, k, v); // insert entry into set
        entriescount++;

	free(k);
        k = NULL; // reset k and v
        v = NULL;
      }
      linecount++;
    }
  }

  // handle if user entered an odd number of lines (i.e. key with no value)
  if (linecount % 2 == 1) {
    free(k);
  }

  printf("\nCount (should be %d): ", entriescount);
  setcount = 0;
  set_iterate(set1, &setcount, entrycount);
  printf("%d\n", setcount);

  printf("\nThe set:\n");
  set_print(set1, stdout, entryprint);
  printf("\n");

  char* found_value = set_find(set1, entrykey); // test set_find
  printf("Value of last key (should be %s): %s\n", entryvalue, found_value); // last key = most recent key passed in by user
  free(entrykey);
  free(entryvalue);

  set_print(set1, stdout, entryprint);
  printf("\n");

  printf("\ndelete the sets...\n");
  set_delete(set1, entrydelete);

  return 0;
}


/* count the non-null entries in the set.
 */
static void entrycount(void* arg, const char* key, void* item)
{
  int* nentries = arg;

  if (nentries != NULL && key != NULL && item != NULL) {
    (*nentries)++;
  }
}

// print an entry
void entryprint(FILE* fp, const char* key, void* item)
{
  const char* keyname = key;
  char* itemname = item;
  if (key == NULL && item == NULL) {
    fprintf(fp, "(null)");
  } else {
    fprintf(fp, "(%s, \"%s\")", keyname, itemname);
  }
}

// delete an entry
void entrydelete(void* item)
{
  if (item != NULL) {
    free(item);
  }
}
