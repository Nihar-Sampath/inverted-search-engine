#include "operations.h"

/* Convert a string to a positive number. Returns 1 on success, 0 on bad input. */
static int parse_positive(const char *s, long long *out)
{
    char *end;
    if (s == NULL || *s == '\0')
        return 0;
    long long v = strtoll(s, &end, 10);
    if (*end != '\0' || v <= 0)
        return 0;
    *out = v;
    return 1;
}

/*
 * Load a database that was saved earlier into the hash table.
 * Every file stored in that database is removed from the file list so it is
 * not read again when "Create database" is used afterwards.
 */
Status update_database(hash_t *hash, flist **head)
{
    char fname[MAX_WORD];
    printf("Enter the saved database file name (.txt): ");
    if (scanf("%255s", fname) != 1)
        return FAILURE;

    int len = strlen(fname);
    if (len < 4 || strcmp(&fname[len - 4], ".txt") != 0)
    {
        printf("ERROR: %s is not a .txt file.\n", fname);
        return FAILURE;
    }

    FILE *fp = fopen(fname, "r");
    if (fp == NULL)
    {
        printf("ERROR: %s does not exist or cannot be opened.\n", fname);
        return FAILURE;
    }

    char *line;
    int lines = 0;

    while ((line = read_line(fp)) != NULL)
    {
        int l = strlen(line);
        if (l > 0 && line[l - 1] == '\r')
            line[--l] = '\0';
        if (l == 0)                         /* ignore blank lines */
        {
            free(line);
            continue;
        }

        /* every line must look like  #...;#  */
        if (l < 2 || line[0] != '#' || line[l - 1] != '#')
            goto invalid;

        char *tok = strtok(line, ";");              /* "#index" */
        if (tok == NULL || tok[0] != '#')
            goto invalid;

        char *word = strtok(NULL, ";");             /* word */
        char *fc   = strtok(NULL, ";");             /* file count */
        long long fcount;
        if (word == NULL || !parse_positive(fc, &fcount))
            goto invalid;

        for (long long i = 0; i < fcount; i++)      /* file;count pairs */
        {
            char *file = strtok(NULL, ";");
            char *cnt  = strtok(NULL, ";");
            long long wc;

            if (file == NULL || !parse_positive(cnt, &wc))
                goto invalid;
            if (insert_word(hash, word, file, wc) == FAILURE)
            {
                printf("ERROR: Memory allocation failed.\n");
                free(line);
                fclose(fp);
                free_database(hash);
                return FAILURE;
            }
        }

        tok = strtok(NULL, ";");                    /* closing "#" */
        if (tok == NULL || strcmp(tok, "#") != 0)
            goto invalid;

        lines++;
        free(line);
        continue;

invalid:
        printf("ERROR: %s is not a valid saved database file.\n", fname);
        free(line);
        fclose(fp);
        free_database(hash);                        /* undo partial load */
        return FAILURE;
    }

    fclose(fp);

    if (lines == 0)
    {
        printf("ERROR: %s is empty.\n", fname);
        return FAILURE;
    }

    /* Files already stored in the database must not be indexed again */
    for (int i = 0; i < TABLE_SIZE; i++)
        for (mnode *m = hash[i].link; m != NULL; m = m->m_link)
            for (snode *s = m->s_link; s != NULL; s = s->link)
                if (remove_from_flist(head, s->fname))
                    printf("INFO: %s is already in the database. Removed from file list.\n", s->fname);

    printf("SUCCESS: Database updated from %s (%d words loaded).\n", fname, lines);
    return SUCCESS;
}
