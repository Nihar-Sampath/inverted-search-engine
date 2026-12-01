#ifndef INVERTED_H
#define INVERTED_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

typedef enum mode{SUCCESS, FAILURE}Status;

typedef struct File_List
{
    char *fname;
    struct File_List *link;
} flist;

typedef struct Subnode
{
    char *fname;
    long long wcount;
    struct Subnode *link;  // Fixed: points to next file node
} snode;

typedef struct Mainnode
{
    char *word;
    int fcount;
    snode *s_link;          // Points to the subnode (file list)
    struct Mainnode *m_link; // Added: points to next word node (collision chain)
} mnode;

typedef struct Hash_table
{
    int index;
    mnode *link;            // Added: points to the first word node in this bucket
} hash_t;



#endif