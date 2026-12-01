#include "operations.h"

/* Print every word, the number of files it is in, and its count in each file. */
void display_database(hash_t *hash)
{
    if (is_database_empty(hash))
    {
        printf("INFO: Database is empty. Create or update the database first.\n");
        return;
    }

    printf("\n%-7s %-25s %-12s %s\n", "[Index]", "[Word]", "[File Count]", "[File : Word Count]");
    printf("---------------------------------------------------------------------------\n");

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        for (mnode *m = hash[i].link; m != NULL; m = m->m_link)
        {
            printf("[%-5d] %-25s %-12d", i, m->word, m->fcount);
            for (snode *s = m->s_link; s != NULL; s = s->link)
                printf(" File: %s : %lld time(s) |", s->fname, s->wcount);
            printf("\n");
        }
    }
    printf("\n");
}
