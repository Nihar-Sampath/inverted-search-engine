#include "operations.h"

Status validate(int argc, char *argv[], flist **head)
{
    if (argc < 2)
    {
        printf("ERROR: Insufficient arguments.\nUsage: %s <file1.txt> <file2.txt> ...\n", argv[0]);
        return FAILURE;
    }

    int files = 0;

    for (int i = 1; i < argc; i++)
    {
        int len = strlen(argv[i]);

        // 1. Check length first to avoid out-of-bounds read, then check ".txt"
        if (len < 4 || strcmp(&argv[i][len - 4], ".txt") != 0)
        {
            printf("INFO: %s is not a .txt file. Skipping.\n", argv[i]);
            continue;
        }

        // 2. Check if file exists and is readable
        FILE *fptr = fopen(argv[i], "r");
        if (fptr == NULL)
        {
            printf("INFO: %s does not exist or cannot be opened. Skipping.\n", argv[i]);
            continue;
        }

        // 3. Check if file contains at least one non-whitespace character
        int c, valid = 0;
        while ((c = fgetc(fptr)) != EOF)
        {
            if (!isspace(c))
            {
                valid = 1;
                break;
            }
        }
        fclose(fptr);

        if (!valid)
        {
            printf("INFO: %s is empty. Skipping.\n", argv[i]);
            continue;
        }

        // 4. Inline insertion into flist (with duplicate check)
        flist *temp = *head;
        flist *prev = NULL;
        int is_duplicate = 0;

        while (temp != NULL)
        {
            if (strcmp(temp->fname, argv[i]) == 0)
            {
                is_duplicate = 1;
                break;
            }
            prev = temp;
            temp = temp->link;
        }

        if (is_duplicate)
        {
            printf("INFO: %s is a duplicate file. Skipping.\n", argv[i]);
            continue;
        }

        // Allocate new flist node
        flist *new_node = malloc(sizeof(flist));
        if (new_node == NULL)
        {
            printf("ERROR: Memory allocation failed.\n");
            return FAILURE;
        }

        // Allocate memory for filename string and copy it
        new_node->fname = malloc(len + 1);
        if (new_node->fname == NULL)
        {
            free(new_node);
            printf("ERROR: Memory allocation failed.\n");
            return FAILURE;
        }
        strcpy(new_node->fname, argv[i]);
        new_node->link = NULL;

        // Attach to head or end of flist
        if (*head == NULL)
        {
            *head = new_node;
        }
        else
        {
            prev->link = new_node;
        }

        files = 1;
        printf("INFO: %s successfully added to file list.\n", argv[i]);
    }

    if (files == 0)
    {
        printf("ERROR: No valid non-empty .txt files found.\n");
        return FAILURE;
    }

    return SUCCESS;
}


/* ================= HELPER FUNCTIONS ================= */

/* Return the hash-table index (0-26) for a word. */
int get_index(const char *word)
{
    unsigned char c = (unsigned char)word[0];

    if (c >= 'a' && c <= 'z')
        return c - 'a';
    if (c >= 'A' && c <= 'Z')
        return c - 'A';
    return 26;                      /* digits, symbols, etc. */
}

/* malloc + copy a string */
static char *dup_string(const char *s)
{
    size_t n = strlen(s) + 1;
    char *p = malloc(n);
    if (p)
        memcpy(p, s, n);
    return p;
}

/*
 * Add 'count' occurrences of 'word' found in file 'fname'.
 *  - word not in table          -> new main node + new sub node
 *  - word present, new file     -> new sub node, fcount++
 *  - word present, same file    -> wcount += count
 */
Status insert_word(hash_t *hash, const char *word, const char *fname, long long count)
{
    int idx = get_index(word);
    mnode *m = hash[idx].link;
    mnode *mprev = NULL;

    while (m != NULL)
    {
        if (strcmp(m->word, word) == 0)
            break;
        mprev = m;
        m = m->m_link;
    }

    if (m == NULL)                  /* first time we see this word */
    {
        m = malloc(sizeof(mnode));
        if (m == NULL)
            return FAILURE;
        m->word = dup_string(word);
        if (m->word == NULL)
        {
            free(m);
            return FAILURE;
        }
        m->fcount = 0;
        m->s_link = NULL;
        m->m_link = NULL;

        if (mprev == NULL)
            hash[idx].link = m;
        else
            mprev->m_link = m;
    }

    snode *s = m->s_link;
    snode *sprev = NULL;

    while (s != NULL)
    {
        if (strcmp(s->fname, fname) == 0)
        {
            s->wcount += count;     /* same word, same file */
            return SUCCESS;
        }
        sprev = s;
        s = s->link;
    }

    snode *ns = malloc(sizeof(snode));
    if (ns == NULL)
        return FAILURE;
    ns->fname = dup_string(fname);
    if (ns->fname == NULL)
    {
        free(ns);
        return FAILURE;
    }
    ns->wcount = count;
    ns->link = NULL;

    if (sprev == NULL)
        m->s_link = ns;
    else
        sprev->link = ns;

    m->fcount++;
    return SUCCESS;
}

/* 1 if every bucket is empty, else 0 */
int is_database_empty(hash_t *hash)
{
    for (int i = 0; i < TABLE_SIZE; i++)
        if (hash[i].link != NULL)
            return 0;
    return 1;
}

/* Free all main nodes and sub nodes */
void free_database(hash_t *hash)
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        mnode *m = hash[i].link;
        while (m != NULL)
        {
            snode *s = m->s_link;
            while (s != NULL)
            {
                snode *snext = s->link;
                free(s->fname);
                free(s);
                s = snext;
            }
            mnode *mnext = m->m_link;
            free(m->word);
            free(m);
            m = mnext;
        }
        hash[i].link = NULL;
    }
}

/* Free the whole file list */
void free_flist(flist **head)
{
    flist *t = *head;
    while (t != NULL)
    {
        flist *next = t->link;
        free(t->fname);
        free(t);
        t = next;
    }
    *head = NULL;
}

/* Remove one file from the file list. Returns 1 if removed, 0 if not found. */
int remove_from_flist(flist **head, const char *fname)
{
    flist *t = *head;
    flist *prev = NULL;

    while (t != NULL)
    {
        if (strcmp(t->fname, fname) == 0)
        {
            if (prev == NULL)
                *head = t->link;
            else
                prev->link = t->link;
            free(t->fname);
            free(t);
            return 1;
        }
        prev = t;
        t = t->link;
    }
    return 0;
}

/* Read one whole line (any length) into a malloc'd string, without '\n'. NULL at EOF. */
char *read_line(FILE *fp)
{
    size_t cap = 256, len = 0;
    char *buf = malloc(cap);
    int c;

    if (buf == NULL)
        return NULL;

    while ((c = fgetc(fp)) != EOF && c != '\n')
    {
        if (len + 1 >= cap)
        {
            cap *= 2;
            char *tmp = realloc(buf, cap);
            if (tmp == NULL)
            {
                free(buf);
                return NULL;
            }
            buf = tmp;
        }
        buf[len++] = (char)c;
    }

    if (c == EOF && len == 0)
    {
        free(buf);
        return NULL;
    }
    buf[len] = '\0';
    return buf;
}
