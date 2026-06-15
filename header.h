#ifndef HEADER_H
#define HEADER_H


// HEADER FILES //

#include <stdio.h>      // printf(), fopen(), fscanf()
#include <stdlib.h>     // malloc(), free()
#include <string.h>     // strcpy(), strcmp()
#include <ctype.h>      // tolower()


// MACROS //

/* Return values */
#define SUCCESS 0
#define FAILURE -1

/* Hash table size
   26 alphabets + 1 special index */
#define HASH_SIZE 27


// FILE LIST NODE //

// Stores validated filenames //

typedef struct file_node
{
    char f_name[50];          // File name

    struct file_node *link;   // Link to next file node

} Flist;


// SUB NODE //

// Stores filename and word count //

typedef struct sub_node
{
    char f_name[50];          // File name

    int w_count;              // Number of times word appears

    struct sub_node *sub_link; // Link to next sub node

} Snode;


//  MAIN NODE //

// Stores word and file count //

typedef struct main_node
{
    char word[50];            // Word stored in database

    int f_count;              // Number of files containing word

    Snode *sub_link;          // Link to sub node list

    struct main_node *main_link; // Link to next main node

} Mnode;


// VALIDATION FUNCTIONS //

// Validate command line arguments //
int validate_cla(int argc, char *argv[], Flist **head);

// Validate file //
int validate_file(char *filename);

// Check duplicate filename //
int check_duplicate(Flist *head, char *filename);


//FILE LIST FUNCTIONS 

// Insert file node at end //
int insert_at_last(Flist **head, char *f_name);

// Print validated file list //
void print_list(Flist *head);


// DATABASE FUNCTIONS //

// Create inverted search database //
int create_db(Flist *head, Mnode *hash_table[]);

// Display database //
int display_db(Mnode *hash_table[]);

// Search word in database //
int search_db(Mnode *hash_table[], char *word);

// Save database into file //
int save_db(Mnode *hash_table[], char *filename);

// Update database from backup file //
int update_db(Mnode *hash_table[], char *filename);


//HELPER FUNCTIONS//

// Create main node //
int create_main_node(Mnode **new_main, char *word);

// Create sub node //
int create_sub_node(Snode **new_sub, char *f_name);

// Generate hash index //
int get_index(char ch);


#endif