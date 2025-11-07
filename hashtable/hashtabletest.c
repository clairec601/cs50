/*
 * hashtabletest.c - test program for CS50 hashtable module
 * largely inspired by bag's test file
 *
 * usage: read keys and values from stdin, each on one line
 *
 * This program is a "unit test" for the hashtable module.
 *
 * Claire Chang
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashtable.h"
#include "set.h"
#include "file.h"

static void entryprint(FILE* fp, const char* key, void* item);
static void entrydelete(void* item);
static void entrycount(void* arg, const char* key, void* item);

/* **************************************** */
int main()
{
  hashtable_t* hashtable1 = NULL;    // one hashtable
  char* entrykey = NULL;             // a key in the hashtable
  char* entryvalue = NULL;           // a value in the hashtable
  char* entry = NULL;                // a name in the hashtable
  int entriescount = 0;              // number of names put in the hashtable
  int hashtablecount = 0;            // number of names found in a hashtable
  int linecount = 0;		     // used for testing user input

  printf("Create first hashtable...\n");
  hashtable1 = hashtable_new(8); // set to 8 slots

  // testing with null
  if (hashtable1 == NULL) {
    fprintf(stderr, "hashtable_new failed for hashtable1\n");
    return 1;
  }

  printf("\nTest with null hashtable, good key, good value...\n");
  hashtable_insert(NULL, "Dartmouth", "College");
  printf("test with null key and value...\n");
  hashtable_insert(hashtable1, NULL, NULL);
  printf("test with null hashtable, null key, null value...\n");
  hashtable_insert(NULL, NULL, NULL);

  printf("\nCount (should be zero): ");
  hashtablecount = 0;
  hashtable_iterate(hashtable1, &hashtablecount, entrycount);
  printf("%d\n", hashtablecount);

  printf("\nTesting hashtable_insert...\n");
  printf("Enter each key on a new line. Then, enter its corresponding value on a new line\n");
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

        hashtable_insert(hashtable1, k, v);
        entriescount++;

        free(k);
        k = NULL; // reset k and v
        v = NULL;
      }
      linecount++;
    }

  }

  // handle if user entered an odd number of lines (i.e. key with no value)
  if (linecount % 2 == 1){
    free(k);
  }

  printf("\nCount (should be %d): ", entriescount);
  hashtablecount = 0;
  hashtable_iterate(hashtable1, &hashtablecount, entrycount);
  printf("%d\n", hashtablecount);

  printf("\nThe hashtable:\n");
  hashtable_print(hashtable1, stdout, entryprint);
  printf("\n");

  char* found_value = hashtable_find(hashtable1, entrykey); // test hashtable_find
  printf("Value of last key (should be %s): %s\n", entryvalue, found_value); // last key = most recent key passed in by user
  free(entrykey);
  free(entryvalue);

  hashtable_print(hashtable1, stdout, entryprint);
  printf("\n");

  printf("\ndelete the hashtables...\n");
  hashtable_delete(hashtable1, entrydelete);

  return 0;
}


/* count the non-null entries in the hashtable.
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
