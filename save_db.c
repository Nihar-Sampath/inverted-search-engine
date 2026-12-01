#include "operations.h"

/*
 * Write the database to a .txt file, one main node per line:
 *   #index;word;file_count;file1;count1;file2;count2;...;#
 */
Status save_database(hash_t *hash)
{
    if (is_database_empty(hash))
    {
        printf("INFO: Database is empty. Nothing to save.\n");
        return FAILURE;
    }

    char fname[MAX_WORD];
    printf("Enter the file name to save the database (.txt): ");
    if (scanf("%255s", fname) != 1)
        return FAILURE;

    int len = strlen(fname);
    if (len < 4 || strcmp(&fname[len - 4], ".txt") != 0)
    {
        printf("ERROR: Backup file must have a .txt extension.\n");
        return FAILURE;
    }

    FILE *fp = fopen(fname, "w");
    if (fp == NULL)
    {
        printf("ERROR: Could not open %s for writing.\n", fname);
        return FAILURE;
    }

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        for (mnode *m = hash[i].link; m != NULL; m = m->m_link)
        {
            fprintf(fp, "#%d;%s;%d;", i, m->word, m->fcount);
            for (snode *s = m->s_link; s != NULL; s = s->link)
                fprintf(fp, "%s;%lld;", s->fname, s->wcount);
            fprintf(fp, "#\n");
        }
    }

    fclose(fp);
    printf("SUCCESS: Database saved to %s\n", fname);
    return SUCCESS;
}
