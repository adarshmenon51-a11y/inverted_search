#ifndef INVERTED_H
#define INVERTED_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 0
#define FAILURE -1

// File list node
typedef struct slist_node
{
    char filename[30];
    struct slist_node *link;
} Slist;

// Subnode
typedef struct subnode
{
    int word_count;
    char fname[30];
    struct subnode *link;
} subnode_t;

// Main node
typedef struct mainnode
{
    int file_count;
    char word[30];
    subnode_t *sublink;
    struct mainnode *link;
} mainnode_t;

// Hash table
typedef struct hash
{
    int index;
    mainnode_t *link;
} hash_t;


// Store filenames into linked list
int cli_to_list(Slist **head, char *argv[]);

// Create database
int create_db(Slist *head, hash_t *arr);

// Display database
int display_db(hash_t *arr);

// Search a word in database
int search_db(hash_t *arr, char *word);

// Save database into file
int save_db(hash_t *arr, char *filename);

// Update database from backup file
int update_db(hash_t *arr, Slist **head, char *filename);

#endif
