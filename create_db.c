#include "operations.h"

/*
 * Read every file in the file list, split it into words and store the words
 * in the hash table.
 *
 * A word is built character by character into 'buffer' until a space, tab or
 * newline (also '\r' for Windows files) or end-of-file is found.
 */
Status create_database(flist *head, hash_t *hash)
{
    if (head == NULL)
    {
        printf("INFO: No files available to create the database.\n");
        return FAILURE;
    }

    char buffer[MAX_WORD];

    for (flist *f = head; f != NULL; f = f->link)
    {
        FILE *fp = fopen(f->fname, "r");
        if (fp == NULL)
        {
            printf("INFO: Could not open %s. Skipping.\n", f->fname);
            continue;
        }

        int c;
        int len = 0;
        long long words = 0;

        while (1)
        {
            c = fgetc(fp);

            if (c == EOF || c == ' ' || c == '\t' || c == '\n' || c == '\r')
            {
                if (len > 0)            /* a complete word is in the buffer */
                {
                    buffer[len] = '\0';
                    if (insert_word(hash, buffer, f->fname, 1) == FAILURE)
                    {
                        printf("ERROR: Memory allocation failed.\n");
                        fclose(fp);
                        return FAILURE;
                    }
                    words++;
                    len = 0;
                }
                if (c == EOF)
                    break;
            }
            else if (len < MAX_WORD - 1)
            {
                buffer[len++] = (char)c;
            }
        }

        fclose(fp);
        printf("INFO: Database created for file %s (%lld words read).\n", f->fname, words);
    }

    printf("SUCCESS: Database creation completed.\n");
    return SUCCESS;
}
