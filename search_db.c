#include "operations.h"

/* Ask for a word and show the files (and counts) it appears in. */
void search_database(hash_t *hash)
{
    if (is_database_empty(hash))
    {
        printf("INFO: Database is empty. Create or update the database first.\n");
        return;
    }

    char word[MAX_WORD];
    printf("Enter the word to search: ");
    if (scanf("%255s", word) != 1)
        return;

    int idx = get_index(word);

    for (mnode *m = hash[idx].link; m != NULL; m = m->m_link)
    {
        if (strcmp(m->word, word) == 0)
        {
            printf("Word \"%s\" is present in %d file(s):\n", m->word, m->fcount);
            for (snode *s = m->s_link; s != NULL; s = s->link)
                printf("  File: %s  ->  %lld time(s)\n", s->fname, s->wcount);
            return;
        }
    }

    printf("Word \"%s\" is not found in the database.\n", word);
}
