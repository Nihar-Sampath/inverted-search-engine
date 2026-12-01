#ifndef OPERATIONS_H
#define OPERATIONS_H

#include "inverted.h"

#define TABLE_SIZE 27      /* 0-25 -> a-z / A-Z, 26 -> everything else */
#define MAX_WORD   256     /* longest word kept (extra characters are dropped) */

/* ---------- argument validation (already written) ---------- */
Status validate(int argc, char *argv[], flist **head);

/* ---------- the five main operations ---------- */
Status create_database(flist *head, hash_t *hash);
void   display_database(hash_t *hash);
void   search_database(hash_t *hash);
Status save_database(hash_t *hash);
Status update_database(hash_t *hash, flist **head);

/* ---------- helper functions ---------- */
int    get_index(const char *word);
Status insert_word(hash_t *hash, const char *word, const char *fname, long long count);
int    is_database_empty(hash_t *hash);
void   free_database(hash_t *hash);
void   free_flist(flist **head);
int    remove_from_flist(flist **head, const char *fname);
char  *read_line(FILE *fp);

#endif
