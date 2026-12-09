#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#define SUCCESS 0
#define FAILURE -1


typedef struct file_node
{
    char *str;
    struct file_node *link;
} Slist;

typedef struct sub_node
{
    int word_count;
    char *file;
    struct sub_node *sub_link;
}Sub_Node;

typedef struct main_node
{
    int filecount;
    char *str;
    Sub_Node *sub_link;
    struct main_node *main_link;
}Main_Node;

typedef struct hash_node
{
    int index;
    Main_Node *link;
}Hash_t;


void create_hash_table(Hash_t *,int);
void hash_insert(Slist **,Hash_t *);
void list(Hash_t *);
void save(Hash_t *);
void load(Hash_t *);
void search(Hash_t *,char *);
#endif