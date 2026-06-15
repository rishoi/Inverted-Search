/*
Name        : RISHA A
Admission ID: 25040A_011

Project Title:
Inverted Search Project

Description:
This project implements an Inverted Search system using the C programming language.

The main goal of this project is to create an index of words from multiple text files
and store the occurrences of each word efficiently using data structures like linked lists.

An inverted index maps each word to the list of files in which it appears,
allowing fast searching across multiple documents.

Operations supported:
1. Create Database (build inverted index from files)
2. Display Database (show stored word-index structure)
3. Search Database (find word occurrences across files)
4. Save Database (store index to a file)
5. Update Database (add/remove files and rebuild index)

The project is modularized using multiple source files and a Makefile
for separate compilation and easy project management.

Files Used:
- main.c
- create_db.c
- display_db.c
- search_db.c
- save_db.c
- update_db.c
- file_list.c
- validation.c
- header.h
- Makefile
*/


#include "header.h"


// Main function //

int main(int argc, char *argv[])
{
    int choice;

    // Flag to check database creation //
    int create_flag = 0;

    // Flag to check database update //
    int update_flag = 0;

    char word[50];
    char backup_file[50];

    
    // Hash table initialization with NULL //
    Mnode *hash_table[HASH_SIZE] = {NULL};

    
    // Head pointer for file linked list //
    Flist *head = NULL;

    
    // Validate command line arguments //
    if (argc > 1)
    {
        if (validate_cla(argc, argv, &head) == FAILURE)
        {
           printf("INFO : Validation failed\n");

           return FAILURE;
        }

        
        printf("\nValidated Successfully\n");

        
        /* Print validated files */
        print_list(head);
    }
    else
    {
        printf("INFO : No text files passed\n");

        printf("INFO : You can update database using backup file\n");
    }

    
    // Infinite loop for menu driven program //
    while (1)
    {
        printf("\n================ MENU ================\n");

        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");

        printf("Enter your choice : ");

        scanf("%d", &choice);

        
        switch (choice)
        {
            // -------- CREATE DATABASE -------- //

            case 1:

                /* Database cannot be created after update */
                if (update_flag == 1)
                {
                    printf("INFO : Database already updated\n");

                    printf("INFO : Create database not possible\n");

                    break;
                }

                
                /* Avoid duplicate database creation */
                if (create_flag == 1)
                {
                    printf("INFO : Database already created\n");

                    break;
                }

                
                /* Create database */
                if (create_db(head, hash_table) == SUCCESS)
                {
                    printf("INFO : Database created successfully\n");

                    create_flag = 1;
                }
                else
                {
                    printf("ERROR : Failed to create database\n");
                }

                break;


            // -------- DISPLAY DATABASE -------- //

            case 2:

                /* Display hash table database */
                display_db(hash_table);

                break;


            // -------- SEARCH DATABASE -------- //

            case 3:

                printf("Enter the word to search : ");

                scanf("%s", word);

                
                /* Search word in database */
                search_db(hash_table, word);

                break;


            // -------- SAVE DATABASE -------- //

            case 4:

                printf("Enter backup file name : ");

                scanf("%s", backup_file);

                
                /* Save database into backup file */
                if (save_db(hash_table, backup_file) == SUCCESS)
                {
                    printf("INFO : Database saved successfully\n");
                }
                else
                {
                    printf("ERROR : Failed to save database\n");
                }

                break;


            // -------- UPDATE DATABASE -------- //

            case 5:

                
                /* Cannot update after create */
                if (create_flag == 1)
                {
                    printf("INFO : Database already created\n");

                    printf("INFO : Update database not possible\n");

                    break;
                }

                
                /* Avoid duplicate update */
                if (update_flag == 1)
                {
                    printf("INFO : Database already updated\n");

                    break;
                }

                
                printf("Enter backup file name : ");

                scanf("%s", backup_file);

                
                /* Update database using backup file */
                if (update_db(hash_table, backup_file) == SUCCESS)
                {
                    printf("INFO : Database updated successfully\n");

                    update_flag = 1;
                }
                else
                {
                    printf("ERROR : Failed to update database\n");
                }

                break;


            // -------- EXIT -------- //

            case 6:

                printf("Exiting...\n");

                return SUCCESS;


            // -------- INVALID CHOICE -------- //

            default:

                printf("Invalid choice\n");
        }
    }

    
    return SUCCESS;
}