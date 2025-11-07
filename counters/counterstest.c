/*
 * counterstest.c - test program for CS50 counters module
 * largely inspired by bag's test file
 *
 * usage: read keys from stdin, each on one line
 *
 * This program is a "unit test" for the counters module.
 *
 * Claire Chang
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "counters.h"
#include "file.h"

static void entrycount(void* arg, const int key, const int count);

/* **************************************** */
int main()
{
  counters_t* counters1 = NULL;         // one counter
  int key = 0;         			// a key in the counter
  int entriescount = 0;            	// number of entries put in the counter
  int counterscount = 0;             	// number of entries found in a counter

  printf("Create first counter...\n");
  counters1 = counters_new();

  // testing with null
  if (counters1 == NULL) {
    fprintf(stderr, "counters_new failed for counters1\n");
    return 1;
  }

  printf("\nTest with null counter, good key...\n");
  counters_add(NULL, 0);
  printf("test with negative key...\n");
  counters_add(counters1, -1);
  printf("test with null counter, negative key...\n");
  counters_add(NULL, -5);

  printf("\nCount (should be zero): ");
  counterscount = 0;
  counters_iterate(counters1, &counterscount, entrycount);
  printf("%d\n", counterscount);

  printf("\nTesting counters_add...\n");
  // read lines from stdin
  entriescount = 0;
  while (!feof(stdin)) {
    char* line = file_readLine(stdin);
    if (line != NULL){
      if (sscanf(line, "%d", &key) == 1) {
        counters_add(counters1, key); // add key
        entriescount++;
      }
    }
    free(line); // free memory
  }

  printf("\nCount (should be %d): ", entriescount);
  counterscount = 0;
  counters_iterate(counters1, &counterscount, entrycount);
  printf("%d\n", counterscount);

  printf("\nThe counter:\n");
  counters_print(counters1, stdout);
  printf("\n");

  int count = counters_get(counters1, key);
  printf("Count of last key: %d\n", count); // last key = most recent key passed in by user

  counters_set(counters1, key, 3); // set last key's count to 3 to test counters_set
  printf("New count of last key: %d\n", counters_get(counters1, key));

  printf("\nThe counter:\n");
  counters_print(counters1, stdout);
  printf("\n");

  printf("\ndelete the counter...\n");
  counters_delete(counters1);
  return 0;
}


/* count the entries in the counter.
 */
static void entrycount(void* arg, const int key, const int count)
{
  int* nkeys = arg;

  if (nkeys != NULL && key >= 0 && count >= 0) {
    (*nkeys) += count;
  }
}
